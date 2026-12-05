#!/usr/bin/env python3
"""
The lab's device window: the real UI, a fake car for it to listen to, and a bar of
controls under the screen. Started by lab.py, which picks the device and the scenario.
"""
import argparse
import os
import struct
import sys
import time
import zlib
from collections.abc import Callable, Iterator
from pathlib import Path

from openpilot.tools.lab.state import CARS, PREFIX, LabState

# the UI reads and writes params as soon as it is imported, keep that inside the lab's prefix
if os.environ.get("OPENPILOT_PREFIX") != PREFIX or "SCALE" not in os.environ:
  sys.exit("lab: start the device with lab.py")

import numpy as np
import raylib_nb as rl

from opendbc.car.car_helpers import interfaces
from openpilot.cereal import log, messaging
from openpilot.common.basedir import BASEDIR
from openpilot.common.hardware.hw import Paths
from openpilot.common.params import Params, ParamKeyFlag
from openpilot.common.git import get_commit, get_commit_date, get_short_branch
from openpilot.common.version import get_version, sunnylink_consent_declined, terms_version, terms_version_sp, training_version
from openpilot.selfdrive.car.helpers import convert_to_capnp
from openpilot.selfdrive.ui.layouts.main import MainLayout
from openpilot.selfdrive.ui.mici.layouts.main import MiciMainLayout
from openpilot.selfdrive.ui.ui_state import device, ui_state
from openpilot.system.ui.lib.application import FontWeight, MouseEvent, MousePos, gui_app
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget

SCALE = float(os.environ["SCALE"])
BAR_HEIGHT = 48  # window pixels
# the bar is drawn in the UI's coordinates, which are scaled to the window. this is one window pixel,
# shrunk on windows too narrow for the bar
PX = min(1.0, gui_app.width * SCALE / 1000) / SCALE

SPEED = 29.0  # m/s, when moving
CRUISE_SPEED = 31.3  # m/s
SETTLE_TIME = 0.6  # seconds a script waits after a touch for animations to finish
NOTE_TIME = 3.0  # seconds the bar shows a note

BAR_COLOR = rl.Color(22, 22, 22, 255)
BUTTON_COLOR = rl.Color(48, 48, 48, 255)
BUTTON_PRESSED_COLOR = rl.Color(72, 72, 72, 255)
BUTTON_ACTIVE_COLOR = rl.Color(23, 134, 68, 255)
TEXT_COLOR = rl.Color(235, 235, 235, 255)
TEXT_DIM_COLOR = rl.Color(120, 120, 120, 255)


def boot(params: Params) -> None:
  """What the manager does to params when a device starts up."""
  for flag in (ParamKeyFlag.CLEAR_ON_MANAGER_START, ParamKeyFlag.CLEAR_ON_ONROAD_TRANSITION,
               ParamKeyFlag.CLEAR_ON_OFFROAD_TRANSITION, ParamKeyFlag.CLEAR_ON_IGNITION_ON):
    params.clear_all(flag)

  for key in params.all_keys():
    default = params.get_default_value(key)
    if default is not None and params.get(key) is None:
      params.put(key, default, block=True)

  params.put("Version", get_version(), block=True)
  # the lab can be started from any directory
  params.put("GitCommit", get_commit(BASEDIR), block=True)
  params.put("GitCommitDate", get_commit_date(BASEDIR), block=True)
  params.put("GitBranch", get_short_branch(BASEDIR), block=True)


def skip_onboarding(params: Params) -> None:
  params.put("HasAcceptedTerms", terms_version, block=True)
  params.put("HasAcceptedTermsSP", terms_version_sp, block=True)
  params.put("CompletedTrainingVersion", training_version, block=True)
  if params.get("CompletedSunnylinkConsentVersion") in (None, "0"):
    # not answered yet. declining also keeps the lab off the network
    params.put("CompletedSunnylinkConsentVersion", sunnylink_consent_declined, block=True)
    params.put_bool("SunnylinkEnabled", False, block=True)


class Vehicle:
  """Stands in for the rest of openpilot: the car's params and the messages the UI listens to."""

  def __init__(self, state: LabState):
    self._state = state
    self._params = Params()
    self._pm = messaging.PubMaster(["deviceState", "pandaStates", "carState", "selfdriveState", "selfdriveStateSP"])
    self._frame = 0
    self._always_offroad = False
    self._mads = False
    self.set_car(state.car)

  def set_car(self, platform: str | None) -> None:
    if platform is None:
      self._params.remove("CarParamsPersistent")
      self._params.remove("CarParamsSPPersistent")
      return

    CarInterface = interfaces[platform]
    CP = CarInterface.get_non_essential_params(platform)
    CP_SP = CarInterface.get_non_essential_params_sp(CP, platform)
    self._params.put("CarParamsPersistent", CP.to_bytes(), block=True)
    self._params.put("CarParamsSPPersistent", convert_to_capnp(CP_SP).to_bytes(), block=True)

  def publish(self) -> None:
    if self._frame % 30 == 0:
      # the UI's always offroad button works by asking the manager to stop
      self._always_offroad = self._params.get_bool("OffroadMode")
      self._mads = self._params.get_bool("Mads")
    self._frame += 1

    state = self._state
    started = state.onroad and not self._always_offroad
    engaged = started and state.engaged
    speed = SPEED if started and state.moving else 0.0

    msg = messaging.new_message("deviceState", valid=True)
    msg.deviceState.started = started
    msg.deviceState.networkType = log.DeviceState.NetworkType.wifi
    msg.deviceState.networkStrength = log.DeviceState.NetworkStrength.great
    self._pm.send("deviceState", msg)

    msg = messaging.new_message("pandaStates", 1, valid=True)
    msg.pandaStates[0].pandaType = log.PandaState.PandaType.dos
    msg.pandaStates[0].ignitionLine = state.onroad
    self._pm.send("pandaStates", msg)

    msg = messaging.new_message("carState", valid=True)
    msg.carState.vEgo = msg.carState.vEgoCluster = speed
    msg.carState.standstill = speed == 0.0
    msg.carState.vCruise = msg.carState.vCruiseCluster = CRUISE_SPEED * 3.6
    msg.carState.cruiseState.available = started
    msg.carState.cruiseState.enabled = engaged
    msg.carState.cruiseState.speed = CRUISE_SPEED
    self._pm.send("carState", msg)

    msg = messaging.new_message("selfdriveState", valid=True)
    msg.selfdriveState.enabled = msg.selfdriveState.active = engaged
    msg.selfdriveState.engageable = started
    msg.selfdriveState.state = "enabled" if engaged else "disabled"
    self._pm.send("selfdriveState", msg)

    msg = messaging.new_message("selfdriveStateSP", valid=True)
    mads = msg.selfdriveStateSP.mads
    mads.available = started and self._mads
    mads.enabled = mads.active = engaged and self._mads
    mads.state = "enabled" if mads.enabled else "disabled"
    self._pm.send("selfdriveStateSP", msg)


def screenshot(path: Path, bar_height: int) -> None:
  """Save the device's screen, without the bar, as a PNG."""
  frame = rl.cpu.screen()[::-1]  # rows are bottom up
  rgb = frame[:frame.shape[0] - bar_height, :, :3]
  height, width, _ = rgb.shape
  rows = np.insert(rgb.reshape(height, -1), 0, 0, axis=1)  # each PNG row starts with its filter type

  def chunk(kind: bytes, data: bytes) -> bytes:
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

  path.parent.mkdir(parents=True, exist_ok=True)
  path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)) +
                   chunk(b"IDAT", zlib.compress(rows.tobytes())) + chunk(b"IEND", b""))


class BarButton(Widget):
  def __init__(self, text: Callable[[], str], click_callback: Callable[[], None], active: Callable[[], bool] = lambda: False):
    super().__init__()
    self.text = text
    self._active = active
    self.set_click_callback(click_callback)

  def _render(self, rect: rl.Rectangle):
    color = BUTTON_ACTIVE_COLOR if self._active() else BUTTON_PRESSED_COLOR if self.is_pressed else BUTTON_COLOR
    rl.draw_rectangle_rounded(rect, 0.4, 8, color)
    draw_bar_text(self.text(), rect.x + rect.width / 2, rect, TEXT_COLOR if self.enabled else TEXT_DIM_COLOR, centered=True)


def bar_text_width(text: str) -> float:
  return measure_text_cached(gui_app.font(FontWeight.MEDIUM), text, 16 * PX).x


def draw_bar_text(text: str, x: float, rect: rl.Rectangle, color: rl.Color, centered: bool = False) -> None:
  font = gui_app.font(FontWeight.MEDIUM)
  size = measure_text_cached(font, text, 16 * PX)
  position = rl.Vector2(x - size.x / 2 if centered else x, rect.y + (rect.height - size.y) / 2)
  rl.draw_text_ex(font, text, position, 16 * PX, 0, color)


class Bar(Widget):
  """The controls under the device's screen."""

  def __init__(self, state: LabState, vehicle: Vehicle):
    super().__init__()
    self._state = state
    self._vehicle = vehicle
    self._cars = list(CARS) if state.car in CARS else [state.car, *CARS]
    self._note = ""
    self._note_until = 0.0

    engaged = BarButton(lambda: "engaged", lambda: self._toggle("engaged"), lambda: state.engaged)
    moving = BarButton(lambda: "moving", lambda: self._toggle("moving"), lambda: state.moving)
    for button in (engaged, moving):
      button.set_enabled(lambda: state.onroad)

    self._buttons = [
      BarButton(lambda: "onroad", lambda: self._toggle("onroad"), lambda: state.onroad),
      engaged,
      moving,
      BarButton(lambda: state.car.replace("_", " ").lower() if state.car else "no car", self._next_car),
      BarButton(lambda: "screenshot", self._screenshot),
    ]

  def _toggle(self, name: str) -> None:
    setattr(self._state, name, not getattr(self._state, name))
    if not self._state.onroad:
      self._state.engaged = self._state.moving = False
    self._state.save()

  def _next_car(self) -> None:
    self._state.car = self._cars[(self._cars.index(self._state.car) + 1) % len(self._cars)]
    self._vehicle.set_car(self._state.car)
    self._state.save()

  def _screenshot(self) -> None:
    name = f"{'tizi' if gui_app.big_ui() else 'mici'}-{time.strftime('%Y%m%d-%H%M%S')}.png"
    path = Path(Paths.comma_home()) / "screenshots" / name
    screenshot(path, BAR_HEIGHT)
    print(f"lab: saved {path}", flush=True)
    self._note = f"saved {name}"
    self._note_until = time.monotonic() + NOTE_TIME

  def _render(self, rect: rl.Rectangle):
    rl.draw_rectangle_rec(rect, BAR_COLOR)

    pad = 8 * PX
    x = rect.x + pad
    for button in self._buttons:
      width = bar_text_width(button.text()) + 28 * PX
      button.render(rl.Rectangle(x, rect.y + pad, width, rect.height - 2 * pad))
      x += width + pad

    # a note, or else where the pointer is on the device's screen
    text = self._note if time.monotonic() < self._note_until else ""
    mouse = gui_app.last_mouse_event.pos
    if not text and 0 <= mouse.x < gui_app.width and 0 <= mouse.y < gui_app.height:
      text = f"{int(mouse.x)}, {int(mouse.y)}"
    if text:
      draw_bar_text(text, rect.x + rect.width - pad - bar_text_width(text), rect, TEXT_DIM_COLOR)


Point = tuple[float, float]
Step = tuple[str, tuple]


def parse_script(text: str) -> list[Step]:
  """Steps are separated by ';': tap X,Y | swipe X1,Y1 X2,Y2 [SECONDS] | wait SECONDS | shot PATH"""
  def point(arg: str) -> Point:
    x, y = arg.split(",")
    return float(x), float(y)

  steps: list[Step] = []
  for step in filter(None, map(str.strip, text.split(";"))):
    name, *args = step.split()
    try:
      if name == "tap" and len(args) == 1:
        steps.append(("touch", (point(args[0]), point(args[0]), 0.05)))
      elif name == "swipe" and len(args) in (2, 3):
        steps.append(("touch", (point(args[0]), point(args[1]), float(args[2]) if len(args) == 3 else 0.2)))
      elif name == "wait" and len(args) == 1:
        steps.append(("wait", (float(args[0]),)))
      elif name == "shot" and len(args) == 1:
        steps.append(("shot", (Path(args[0]),)))
      else:
        raise ValueError
    except ValueError:
      raise ValueError(f"can't read script step '{step}'") from None
  return steps


def send_touch(position: Point, pressed: bool = False, released: bool = False) -> None:
  event = MouseEvent(MousePos(*position), 0, pressed, released, not released, time.monotonic())
  # there is no public way to feed the UI a touch, the UI's replay test does the same
  with gui_app._mouse._lock:
    gui_app._mouse._events.append(event)


def wait(seconds: float) -> Iterator[None]:
  until = time.monotonic() + seconds
  while time.monotonic() < until:
    yield


def touch(start: Point, end: Point, seconds: float) -> Iterator[None]:
  """Press at start, move to end over the given time, then release."""
  began = time.monotonic()
  send_touch(start, pressed=True)
  yield
  while (elapsed := time.monotonic() - began) < seconds:
    t = elapsed / seconds
    send_touch((start[0] + (end[0] - start[0]) * t, start[1] + (end[1] - start[1]) * t))
    yield
  send_touch(end)
  yield
  send_touch(end, released=True)
  yield from wait(SETTLE_TIME)


def play(steps: list[Step], bar_height: int) -> Iterator[None]:
  """Runs a script, one frame for each value it yields."""
  for name, args in steps:
    if name == "touch":
      yield from touch(*args)
    elif name == "wait":
      yield from wait(*args)
    else:
      screenshot(args[0], bar_height)
      print(f"lab: saved {args[0]}", flush=True)
      yield


def main():
  parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  parser.add_argument("--boot", action="store_true", help="start like a device that was just turned on, not one that is reloading")
  parser.add_argument("--onboarding", action="store_true", help="don't skip the terms and the training guide")
  parser.add_argument("--headless", action="store_true", help="no window, quit when the script ends")
  parser.add_argument("--script", default="", help=parse_script.__doc__)
  args = parser.parse_args()
  try:
    steps = parse_script(args.script)
  except ValueError as e:
    parser.error(str(e))

  state = LabState.load()
  params = Params()
  if args.boot:
    boot(params)
    if not args.onboarding:
      skip_onboarding(params)
  vehicle = Vehicle(state)

  bar_height = 0 if args.headless else BAR_HEIGHT
  if args.headless:
    rl.set_config_flags(rl.ConfigFlags.FLAG_WINDOW_HIDDEN)
  # the window is sized from this, there is no other way to make room for the bar
  gui_app._scaled_height += bar_height
  gui_app.init_window("comma lab")
  if gui_app.big_ui():
    MainLayout()
  else:
    MiciMainLayout()
  # a real device sleeps and closes the settings when it isn't touched for a while
  device.set_override_interactive_timeout(24 * 60 * 60)

  bar = None if args.headless else Bar(state, vehicle)
  script = play(steps, bar_height)
  script_done = False
  for should_render, _, _ in gui_app.render():
    vehicle.publish()
    ui_state.update()

    if not script_done and next(script, script) is script:
      script_done = True
      if args.headless:
        gui_app.request_close()

    if should_render and bar is not None:
      bar.render(rl.Rectangle(0, gui_app.height, gui_app.width, BAR_HEIGHT / SCALE))


if __name__ == "__main__":
  main()
