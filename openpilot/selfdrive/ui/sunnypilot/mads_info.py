"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from opendbc.sunnypilot.car.tesla.values import MadsScreenButtonType, TeslaFlagsSP
from openpilot.selfdrive.ui.ui_state import ui_state


def mads_limited_settings() -> bool:
  """Whether the platform only supports the fixed MADS configuration. Shared by the tici and mici MADS panels."""
  brand = ""
  if ui_state.is_offroad():
    bundle = ui_state.params.get("CarPlatformBundle")
    if bundle:
      brand = bundle.get("brand", "")
  if not brand:
    brand = ui_state.CP.brand if ui_state.CP is not None else ""

  if brand == "rivian":
    return True
  elif brand == "tesla":
    if ui_state.CP_SP is None or not ui_state.CP_SP.flags & TeslaFlagsSP.HAS_VEHICLE_BUS:
      return True
    screen_button = int(ui_state.params.get("TeslaMadsScreenButton", return_default=True))
    return screen_button == MadsScreenButtonType.OFF
  return False
