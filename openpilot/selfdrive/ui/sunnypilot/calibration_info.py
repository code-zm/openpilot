"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import math

from openpilot.cereal import log, messaging
from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.multilang import tr


def _read_event(param: str):
  data = ui_state.params.get(param)
  if data:
    try:
      return messaging.log_from_bytes(data, log.Event)
    except Exception:
      cloudlog.exception(f"invalid {param}")
  return None


def camera_pointing() -> str:
  """Where the camera is calibrated to point, like "1.2° down, 0.4° left". Empty until it is calibrated."""
  event = _read_event("CalibrationParams")
  if event is None:
    return ""
  calib = event.extrinsicsCalibration
  if calib.calStatus == log.ExtrinsicsCalibration.Status.uncalibrated:
    return ""
  pitch = math.degrees(calib.rpyCalib[1])
  yaw = math.degrees(calib.rpyCalib[2])
  return tr("{:.1f}° {}, {:.1f}° {}").format(abs(pitch), tr("down") if pitch > 0 else tr("up"),
                                              abs(yaw), tr("left") if yaw > 0 else tr("right"))


def calibration_progress() -> list[str]:
  """One sentence for each steering calibration the car uses, same as the tici device panel."""
  lag = _read_event("LiveDelay")
  lag_perc = lag.lateralDelay.calPerc if lag is not None else 0
  lines = [tr("Steering lag calibration is {}% complete.").format(lag_perc) if lag_perc < 100 else
           tr("Steering lag calibration is complete.")]

  torque = _read_event("LiveTorqueParameters")
  # not for cars without torque control
  if torque is not None and torque.lateralTorqueParameters.useParams:
    torque_perc = torque.lateralTorqueParameters.calPerc
    lines.append(tr("Steering torque response calibration is {}% complete.").format(torque_perc) if torque_perc < 100 else
                 tr("Steering torque response calibration is complete."))
  return lines
