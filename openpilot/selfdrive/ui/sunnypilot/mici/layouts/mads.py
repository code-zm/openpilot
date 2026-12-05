"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.selfdrive.ui.mici.widgets.button import BigMultiParamToggle, BigParamControl
from openpilot.selfdrive.ui.sunnypilot.mads_info import mads_limited_settings
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.sunnypilot.mads.helpers import MadsSteeringModeOnBrake
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.widgets.scroller import NavScroller


class MadsLayoutMici(NavScroller):
  def __init__(self):
    super().__init__()
    self._mads_enabled = ui_state.params.get_bool("Mads")
    self._limited = False

    self._mads_toggle = BigParamControl(tr("enable mads"), "Mads", toggle_callback=self._on_mads_toggled,
                                        description=tr("Enable the Modular Assistive Driving System (MADS).\n" +
                                                       "Disable to revert back to stock sunnypilot engagement/disengagement.\n" +
                                                       "MADS settings can only be changed while offroad.\n" +
                                                       "Some platforms only support limited MADS settings, which are then locked."))
    self._main_cruise_toggle = BigParamControl(tr("toggle with\nmain cruise"), "MadsMainCruiseAllowed",
                                               description=tr("Toggle MADS with the main cruise button.\n" +
                                                              "Note: For vehicles without LFA/LKAS button, disabling this will prevent " +
                                                              "lateral control engagement."))
    self._unified_engagement_toggle = BigParamControl(tr("unified\nengagement"), "MadsUnifiedEngagementMode",
                                                      description=tr("Unified Engagement Mode (UEM): engage lateral and longitudinal control " +
                                                                     "with cruise control engagement.\n" +
                                                                     "Note: Once lateral control is engaged via UEM, it will remain engaged " +
                                                                     "until it is manually disabled via the MADS button or car shut off."))
    # indexed by MadsSteeringModeOnBrake
    self._steering_mode_options = [tr("remain active"), tr("pause"), tr("disengage")]
    self._steering_mode_toggle = BigMultiParamToggle(tr("steering\non brake"), "MadsSteeringMode", self._steering_mode_options,
                                                     description=tr("Choose how Automatic Lane Centering (ALC) behaves after the brake pedal " +
                                                                    "is manually pressed in sunnypilot.\n" +
                                                                    "Remain Active: ALC will remain active when the brake pedal is pressed.\n" +
                                                                    "Pause: ALC will pause when the brake pedal is pressed.\n" +
                                                                    "Disengage: ALC will disengage when the brake pedal is pressed."))

    self._scroller.add_widgets([
      self._mads_toggle,
      self._main_cruise_toggle,
      self._unified_engagement_toggle,
      self._steering_mode_toggle,
    ])

    # MADS is set up when the car starts, so everything here is offroad only
    self._mads_toggle.set_enabled(ui_state.is_offroad)
    for item in (self._main_cruise_toggle, self._unified_engagement_toggle, self._steering_mode_toggle):
      item.set_visible(lambda: self._mads_enabled)
      item.set_enabled(lambda: ui_state.is_offroad() and not self._limited)

  def show_event(self):
    super().show_event()
    self._update_toggles()

  def _on_mads_toggled(self, checked: bool):
    self._mads_enabled = checked

  def _update_toggles(self):
    params = ui_state.params

    self._limited = mads_limited_settings()
    if self._limited:
      # These platforms only support one configuration, which the car interface also applies on startup.
      # Store it now so the params match the locked toggles, same as the tici panel.
      params.remove("MadsMainCruiseAllowed")
      params.put_bool("MadsUnifiedEngagementMode", True)
      params.put("MadsSteeringMode", MadsSteeringModeOnBrake.DISENGAGE)
      main_cruise, unified_engagement, steering_mode = False, True, MadsSteeringModeOnBrake.DISENGAGE
    else:
      main_cruise = params.get_bool("MadsMainCruiseAllowed")
      unified_engagement = params.get_bool("MadsUnifiedEngagementMode")
      steering_mode = params.get("MadsSteeringMode", return_default=True)

    # Refresh from params to mirror external changes
    self._mads_enabled = params.get_bool("Mads")
    self._mads_toggle.set_checked(self._mads_enabled)
    self._main_cruise_toggle.set_checked(main_cruise)
    self._unified_engagement_toggle.set_checked(unified_engagement)
    self._steering_mode_toggle.set_value(self._steering_mode_options[steering_mode])
