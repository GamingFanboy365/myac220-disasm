# Colorful Box (COLORFUL BOX)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 425 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 21 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 425` |

A falling-block puzzle with small pieces of one, two or three coloured cubes, dropped into a
well. The clearing rule was not seen. Program 0x51 also runs [Air Defense](420-air-defense.md),
[Bubble Shooter](423-bubble-shooter.md) and other Mini Games.

Code entry points *(code, bank 5)*: case 425 of the program's main switch, at 0x08FBDF, calls
**`colorfulbox_main` (0x095831)**, then the frame wait with argument 2 (call at 0x08FBE8).

## Gameplay

*(observed)*

- "START!" on a black band. HUD at the right: a slanted **next piece** window, **LEVEL 00** and
  **SCORES 00000**. A thin vertical gauge with a green light runs between the well and the HUD;
  its light climbed during play.
- The well is about 12 cubes wide with a faint grid. Pieces seen: three pink cubes in a line
  (turning between horizontal and vertical), two green cubes joined at a diagonal, a single red
  cube and a single yellow cube.
- Pieces fall slowly and stack. Single red cubes landed in places the player had not steered them
  to (bottom corners), so some pieces may drop by themselves or be placed at random
  *(not determined)*.
- No clear happened in 3 000 frames (SCORES stayed 00000, LEVEL 00). No game over either.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the piece *(observed)* |
| A or Up | turn the piece *(inferred: the pink bar turned; which key did it was not isolated)* |
| Down | probably drop faster *(inferred)* |
| B | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START! → play *(observed)*.

## Graphics

*(observed)* A dark metal frame around a deep blue/green grid, glossy cubes with a star mark in
each, a green circuit-board style backdrop and metal HUD plates.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 180–215 sample starts per 500 frames through the runs,
13–14 distinct waves (a short music loop *(inferred)*).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `colorfulbox_main` | 0x095831 | per-frame handler |

## Open questions

- The clearing rule (colour groups or full rows?), what the side gauge measures, and scoring.
