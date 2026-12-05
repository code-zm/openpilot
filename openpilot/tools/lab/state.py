"""
The scenario the lab's bar controls. lab.py writes the starting state and device.py
keeps it up to date, so the UI comes back in the same scenario after a reload.
"""
import json
from dataclasses import asdict, dataclass
from pathlib import Path

from openpilot.common.hardware.hw import Paths

# keeps the lab's params and messages apart from a real openpilot on the same machine
PREFIX = "_lab"

# one car per kind of UI behavior, None is a device that has never seen a car
CARS = ("TOYOTA_COROLLA_TSS2", "HYUNDAI_IONIQ_6", "HONDA_CIVIC_2022", "RIVIAN_R1", "TESLA_MODEL_Y", None)


@dataclass
class LabState:
  onroad: bool = False
  engaged: bool = False
  moving: bool = False
  car: str | None = CARS[0]

  @staticmethod
  def path() -> Path:
    return Path(Paths.comma_home()) / "lab.json"

  @classmethod
  def load(cls) -> "LabState":
    return cls(**json.loads(cls.path().read_text()))

  def save(self) -> None:
    self.path().write_text(json.dumps(asdict(self)))
