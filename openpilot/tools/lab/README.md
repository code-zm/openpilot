# Lab

A comma device on your desktop, for working on the UI without a device or a car. It opens a window with the real UI in it, the same code that runs on the device, and a bar of controls under the screen. Save a Python file and the UI restarts with your change.

```bash
# from a built checkout, with the virtual environment active
openpilot/tools/lab/lab.py          # comma 4
openpilot/tools/lab/lab.py --big    # comma 3X
```

The mouse is your finger: click to tap, drag to swipe, hold for a long press.

## The bar

| Button | What it does |
|---|---|
| onroad | Turns the car on and off. |
| engaged | Engages openpilot. Needs the car to be on. |
| moving | Drives at highway speed instead of standing still. Needs the car to be on. |
| the car's name | Switches to the next car. They are picked for how differently the UI treats them: the Rivian and the Tesla only get limited MADS settings, and "no car" is a device that was never plugged into one. |
| screenshot | Saves the screen, without the bar, to `~/.comma_lab/screenshots/`. |

The numbers on the right are where the pointer is on the device's screen, in the pixels that layouts are written in.

## Options

| Option | |
|---|---|
| `--big` | comma 3X (2160x1080) instead of comma 4 (536x240). |
| `--scale N` | Window pixels per device pixel. Defaults to 2 for the comma 4 and 0.5 for the comma 3X. |
| `--car PLATFORM` | The car to start with, like `RIVIAN_R1`, or `none`. Any platform openpilot knows works, not only the ones the bar cycles through. |
| `--onroad`, `--engaged`, `--moving` | Start with those buttons already on. |
| `--onboarding` | Show the terms and the training guide, which are otherwise skipped. Use it with `--fresh`. |
| `--fresh` | Erase the lab device's settings first. |
| `--script STEPS` | Touches to play at startup and after every reload. See below. |
| `--headless` | No window: play the script and quit. |

## Scripts

A script takes you back to the screen you are working on after every reload, or takes screenshots without opening a window. Steps are separated by `;` and positions are in device pixels:

| Step | |
|---|---|
| `tap X,Y` | |
| `swipe X1,Y1 X2,Y2 [SECONDS]` | Takes 0.2 seconds unless you say otherwise. |
| `wait SECONDS` | |
| `shot PATH` | Saves the screen as a PNG. |

```bash
# reopen the settings after every reload
openpilot/tools/lab/lab.py --script "tap 268,120"

# a screenshot of the comma 4 while driving, without a window
openpilot/tools/lab/lab.py --headless --engaged --moving --script "wait 4; shot onroad.png"
```

## What it keeps and what it fakes

The lab device has its own settings in `~/.comma_lab`, separate from any openpilot you run on the same machine. They last between launches like they do on a real device, until you pass `--fresh`.

Only the UI is real. The car is a handful of messages, so there is no camera picture and no driving model behind the onroad screen, and the device is never registered, so nothing that needs comma connect or sunnylink works.
