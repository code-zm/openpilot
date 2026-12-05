#!/usr/bin/env python3
"""
A comma device on your desktop: the real UI in a window, driven by a fake car,
restarted whenever the code changes. See README.md.
"""
import argparse
import os
import signal
import subprocess
import sys
import time
from pathlib import Path

from openpilot.common.basedir import BASEDIR
from openpilot.common.prefix import OpenpilotPrefix
from openpilot.tools.lab.state import PREFIX, LabState

POLL_TIME = 0.5  # seconds between checks for changed code
DEFAULT_SCALE = {False: 2.0, True: 0.5}  # by big, both make a window about 1080 pixels wide


def code_mtimes() -> dict[str, float]:
  mtimes = {}
  for root, dirs, files in os.walk(os.path.join(BASEDIR, "openpilot")):
    dirs[:] = [d for d in dirs if d not in ("third_party", "__pycache__")]
    for name in files:
      if name.endswith(".py"):
        path = os.path.join(root, name)
        try:
          mtimes[path] = os.stat(path).st_mtime
        except FileNotFoundError:  # an editor's temporary file
          pass
  return mtimes


def main() -> int:
  parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
  parser.add_argument("--big", action="store_true", help="comma 3X (2160x1080) instead of comma 4 (536x240)")
  parser.add_argument("--scale", type=float, help="window pixels per device pixel (default: 2 for comma 4, 0.5 for comma 3X)")
  parser.add_argument("--car", help="platform to start with, e.g. RIVIAN_R1, or 'none' for a device that has never seen a car")
  parser.add_argument("--onroad", action="store_true", help="start with the car on")
  parser.add_argument("--engaged", action="store_true", help="start engaged (implies --onroad)")
  parser.add_argument("--moving", action="store_true", help="start driving (implies --onroad)")
  parser.add_argument("--fresh", action="store_true", help="erase the lab device's settings first")
  parser.add_argument("--onboarding", action="store_true", help="don't skip the terms and the training guide")
  parser.add_argument("--script", default="",
                      help="touches to play at startup and after every reload, in device pixels. " +
                           "steps are separated by ';': tap X,Y | swipe X1,Y1 X2,Y2 [SECONDS] | wait SECONDS | shot PATH")
  parser.add_argument("--headless", action="store_true", help="no window: play the script and quit")
  args = parser.parse_args()
  if args.headless and not args.script:
    parser.error("--headless needs a --script")

  state = LabState(onroad=args.onroad or args.engaged or args.moving, engaged=args.engaged, moving=args.moving)
  if args.car is not None:
    from opendbc.car.values import PLATFORMS
    state.car = None if args.car.lower() == "none" else args.car.upper()
    if state.car is not None and state.car not in PLATFORMS:
      parser.error(f"unknown car '{args.car}', pick one of: {', '.join(sorted(PLATFORMS))}")

  os.environ["OPENPILOT_PREFIX"] = PREFIX
  os.environ["BIG"] = "1" if args.big else "0"
  os.environ["SCALE"] = str(args.scale or DEFAULT_SCALE[args.big])

  prefix = OpenpilotPrefix(PREFIX)
  if args.fresh:
    prefix.clean_dirs()
  prefix.create_dirs()
  state.save()

  command = [sys.executable, str(Path(__file__).with_name("device.py")), "--script", args.script]
  command += ["--onboarding"] * args.onboarding + ["--headless"] * args.headless
  if args.headless:
    return subprocess.run([*command, "--boot"]).returncode

  # so the window doesn't outlive a launcher that gets stopped by something other than ctrl-c
  signal.signal(signal.SIGTERM, lambda *_: sys.exit(0))
  mtimes = code_mtimes()
  device = subprocess.Popen([*command, "--boot"])
  crashed = False
  try:
    while True:
      time.sleep(POLL_TIME)
      returncode = device.poll()
      if returncode in (0, 2):  # the window was closed, or the arguments were wrong
        return returncode

      if (new_mtimes := code_mtimes()) != mtimes:
        mtimes = new_mtimes
        print("lab: code changed, reloading", flush=True)
        device.terminate()
        device.wait()
        device = subprocess.Popen(command)
        crashed = False
      elif returncode is not None and not crashed:
        print("lab: the UI crashed, it will restart when the code changes", flush=True)
        crashed = True
  except KeyboardInterrupt:
    return 0
  finally:
    device.terminate()


if __name__ == "__main__":
  sys.exit(main())
