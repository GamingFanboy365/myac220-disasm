# Curling

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 30 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Main menu carousel, entry 12 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 130 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 30` |
| Start at the settings screen | `myac220emu ROM -c 130` |

One player against the computer, throwing stones in turn at a target. Program 0x32 is shared with
Ice Hockey and City Battle.

Code entry points *(code, bank 3)*:

- Start-up copies the catalog number to RAM 0x2155 at 0x0B5A30; getter 0x0B7135.
- The dispatcher at 0x0B3AD4 (table at CPU 0x800B) sends slot 30 to 0x0B3AFF, which calls
  **0x0AC036** and then the frame wait 0x0AFF98 with argument 2 (logic every second frame).
- Settings: slot 130 → 0x0A1842 → **0x0941DE** in bank 0.

## Gameplay

*(observed)*

- The HUD at the top left shows **1P** and **COM** scores (both 0 in the runs) and, beside each, a
  row of small markers that count the stones left.
- A turn starts behind the thrower, looking down the sheet. The view then switches by itself to a
  top-down view of the house (the target circles) with a blue arrow from the bottom, and then back
  to the thrower.
- A vertical yellow bar appears next to the thrower; the thrower slides forward and releases the
  stone.
- The camera follows the stone down the sheet. Two brooms work in front of it. The house comes into
  view and the stone stops; a top-down house view shows where it lies.
- The computer then throws in the same way (red cap, cyan shirt, cyan stones; the player's stones
  are yellow).
- A full end and the scoring were not followed to the end in the runs (2 700 frames).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | aim: with Left held during the top-down view the arrow leaned left; without input it stayed straight *(observed)* |
| A | leave the aiming view, then set the power with the yellow bar *(inferred from timing: the view changed after A at frame 330, and the bar and the throw followed A presses)* |
| Up / A during the slide | sweeping? Not determined *(no visible difference in one run)* |
| B | effect not determined |

## Settings screen

Title "CURLING SETTINGS" *(observed)*:

- **CHOOSE TEAM**: four heads (red cap, blue cap, orange, green cap; the same heads as Bowling and
  Ice Hockey).
- **CHOOSE DIFFICULTY**: EASY / MEDIUM / HARD, changed with Left/Right.
- Footer: SELECT, A OK, B BACK.

With the blue head the player's thrower wore a blue cap and purple shirt, the same as the `-c 30`
default *(observed)*. The effect of the difficulty was not measured.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x094DAE (bank 0);
the game reads RAM 0x0001 at 0x0AB4C3 (bank 3).

## Screens and modes

Settings → thrower view → house preview → throw → stone follow → house view → computer's turn
*(observed)*. End-of-end and end-of-game screens were not reached.

## Graphics

*(observed)*

- Thrower view: a stadium backdrop with stands, a large screen and a sky, the sheet in
  perspective with blue V-shaped markings and a near house ring.
- Follow view: a white sheet with blue side markings, a red line and the brooms.
- Top-down house view: red and blue rings on grey ice with dark side panels.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 30`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 89 distinct sprite images (2-bpp 20, 4-bpp 42,
6-bpp 27; most common sizes 64×16 (16), 64×8 (9), 16×16 (9)), 2 layer images and no meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Wave 0x122951 is started about 25 times (a short
repeating sample), wave 0x197B33 plays at the start, and short effects (0x182C2F, 0x182D03 and
others) accompany the throws. The recorded level is higher while a stone is moving.

## Unused content

None found yet. Checked: all four teams and the three difficulty values are selectable.

## Notes for ports

- Logic every second frame (wait argument 2).
- The house preview appears without input before each throw.
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code, bank 3)* `curling_main` (0x0AC036) is the per-frame handler; `curling_clear_work_ram`
(0x0AB4F6) and `curling_init_graphics` (0x0ABFB6) run on entry. No game routines have been named
yet.

## Open questions

- Exact controls for power, curl and sweeping.
- Number of stones and ends; scoring display.
- Effect of the difficulty setting.
