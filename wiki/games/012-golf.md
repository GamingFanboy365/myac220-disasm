# Golf

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 12 |
| Program ID | 0x02 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 2 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 112 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 12` |
| Start at the settings screen | `myac220emu ROM -c 112` |

Stroke-play golf seen from behind the golfer, with an overhead map for aiming.

Code entry points *(code, bank 0)*: in bank 0's dispatch table at CPU 0x8194, slot 12 lands on
0x0A1666, which calls **0x05CC41** (per-frame routine) and then the frame wait 0x0A6E50 with
argument 1 (runs every frame, 384 catalog reads in 400 frames *(observed)*). Slot 112 lands on
0x0A167A, which calls **0x09F7B9** (settings screen).

## Gameplay

*(observed)*

1. A fly-over of the hole with "Hole 1", "Par 4" and "Yardage 400Y" for the first hole. It lasted
   about 8 s in the runs made and ended shortly after an A press, so A may skip it (not confirmed).
2. The shot view: the golfer from behind, a HUD with "Hole 1 Par 4", "PIN 400y", the character's
   face with a stroke count, a wind arrow with "6 mph", the club and its range at bottom left
   (for example "3W 242y"), an aim marker with the club range above the fairway, and a curved
   power arc with a ball icon at the right.
3. Left/Right switch to an overhead view of the hole where the aim marker moves; A returns to the
   shot view.
4. A shot: after A presses the power arc moved, the golfer swung, the camera followed the ball
   from behind, then cut to an overhead view of the landing spot.

The exact number of A presses per swing (power and accuracy steps) was not worked out.

## Controls

| Button | Action |
|--------|--------|
| A | leave the aim view; start / set the swing *(observed)*; possibly skip the fly-over *(inferred)* |
| Left / Right | aim; shows the overhead view while aiming *(observed)* |
| Up / Down | change club (1W → 3W seen with Up) *(observed)* |
| B | no visible effect in the shot view *(observed, one test)* |

## Settings screen

Title "GOLF SETTINGS", one page *(observed)*:

- **CHOOSE CHARACTER**: Name, Power and Skill stars and a portrait. Right cycles Emily (power 3,
  skill 5, the default) → Jack (4, 4) → Sarah (4, 5) → Ryan (5, 4) → Emily.
- **CHOOSE HOLES**: 3 or 6. Left and Right both toggle between the two; no third value appeared.
- A = OK starts the round, B = BACK.

The character chosen does not obviously change the golfer drawn in the shot view in the one run
made (the golfer looked the same blue-cap, fair-haired figure); not checked carefully.

Hand-over *(code)*: at launch the settings code writes 0x0378 to RAM 0x0001 at 0x09FE8C, the same
marker scheme as Tennis (0x03E7 / 0x0378 then values from RAM 0x0000); the game reads RAM 0x0001
at 0x0A4E18 shortly after start.

## Screens and modes

Settings → fly-over → shot view ↔ overhead aim view → ball-flight view → landing view
*(observed)*. Scorecard, later holes and the end of the round: not reached yet.

## Graphics

*(observed)* The fly-over and the aim view use a large overhead picture of the hole (fairway
stripes, trees, bunkers, green). The shot view is a pseudo-3D scene with sky, tree line and
mountains. HUD text is drawn in a small yellow font.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 12`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 114 distinct sprite images (2-bpp 18, 4-bpp 83,
6-bpp 13; most common sizes 64×64 (24), 32×32 (15), 8×16 (14)), 68 layer images and 8 meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Music plays during the fly-over (several samples
in the 0x1789E8–0x1968AA wave range start together from frame 14 and repeat). Once the shot view
starts the level drops to near silence with short effects (for example waves 0x0E244D at the
start of the shot view, 0x0EB359 repeating while aiming, 0x0F6C83 around the swing).

## Unused content

None found yet. Checked: all four characters and both hole counts are selectable. Not checked:
whether more than six holes exist in the data, and whether the characters differ in play.

## Notes for ports

- Runs every frame (wait argument 1).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378 (see Settings screen and the
  Tennis article for the layout of that block).

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602); the game
side has few named routines yet.

| Routine or RAM | Address | Role |
|---|---|---|
| `golf_settings` | 0x09F7B9 | settings screen (catalog 112): A/B page forward/back, Up/Down row, Left/Right value |
| `golf_settings_write_handoff` | 0x09FE78 | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `golf_main` | 0x05CC41 | per-frame game handler (screen 12) |
| `golf_init` | 0x0A4E37 | first-frame set-up |

## Open questions

- How many presses make a swing, and what do power and accuracy depend on?
- Does wind change between holes, and does the character's Power / Skill change the shot?
- How many distinct holes are stored? Settings offer only 3 or 6.
