# PaoPao (PAOPAO)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 59 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 10 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 59` |

An auto-running jumping game: an ostrich runs to the right through a tropical landscape, jumping
over obstacles and picking up stars and gems. Program 0x12 also runs
[Cups Changing](058-cups-changing.md), [Polar Slot Machine](081-polar-slot-machine.md),
[30 Degree](057-30-degree.md), the hidden [Diamond Forest](060-diamond-forest.md) and other Mini
Games.

Code entry points *(code, bank 1)*: case 59 of the program's main switch, at 0x0C3B1C, calls
**`paopao_main` (0x09A1D0)**, then the frame wait with argument 1 (call at 0x0C3B25).

## Gameplay

*(observed)*

- HUD: three hearts at top left and **SCORE 00000** at top right. The game starts straight away,
  with a wooden arrow signpost at the start.
- The ostrich runs on its own; the scenery (palm trees, grey rocks, flowers, mushrooms) scrolls
  past. Obstacles on the ground: rocks, small blue ponds, tree stumps and a banana skin.
- Pick-ups float in the air: gold stars, red and blue gems. A star gave **+50** (shown as a
  floating "+50") and another pick-up +10 (score 50 → 60).
- Running into an obstacle costs half a heart (the hearts turn from red to blue in halves).
- With all hearts gone: **GAME OVER!**, the ostrich lies in a pond, then the main menu (log exit
  at frame 2 388 in the scripted run, 2 682 with no input).

## Controls

| Button | Action |
|--------|--------|
| A | jump *(observed)* |
| Left / Right | the ostrich's position on screen shifted a little *(observed; not confirmed as control)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → GAME OVER! → main menu *(observed)*. No level structure was seen; it may be an endless run
*(inferred)*.

## Graphics

*(observed)* Pre-rendered style scenery (palms, boulders, grass) with a large 3D-looking ostrich;
bright pixel hearts and orange score digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 210–265 sample starts per 500 frames for the whole
game, with or without input.

## Unused content

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.

### Code map

*(code, bank 1)* `paopao_main` (0x09A1D0) is the per-frame handler; `paopao_init` (0x09A211)
sets up the screen and 37 RAM words on entry. No game routines have been named yet.

## Open questions

- Values of the different pick-ups; whether speed rises; whether there is a distance goal.
