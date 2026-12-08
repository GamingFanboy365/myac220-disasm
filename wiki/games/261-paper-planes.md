# Paper Planes (PAPER PLANES)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 261 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 15 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 261` |

A gliding game: a paper plane launched from a window drifts down the face of a tall brick tower
and must avoid the ledges that stick out of the wall. Program 0x11 also runs
[Gather Eggs](052-gather-eggs.md), [Pair Match](043-pair-match.md),
[Brick Blaster](050-brick-blaster.md), [Forest Adventure](251-forest-adventure.md) and other Mini
Games.

Code entry points *(code, bank 1)*: case 261 of the program's main switch, at 0x0C3DDB, calls
**`paperplanes_main` (0x0CBEDE)**, then the frame wait with argument 2 (call at 0x0C3DE4).

## Gameplay

*(observed)*

- HUD: **LEVEL 1** at top left and a counter **000/040** at top right; a column of five spare
  paper planes on the sky strip at the right edge.
- The plane starts in a window near the top of the tower. The wall scrolls upward as the plane
  sinks, revealing red brick ledges of different widths and more windows.
- The counter went up by one at a time (000 → 011) as the plane descended; it probably counts
  ledges or floors passed, with 40 needed to finish the level *(inferred)*.
- Hitting a ledge makes the plane burst in a green splash and costs one spare plane.
- With no input the planes crashed one after another: **GAME OVER** at about frame 1 500 with
  011/040, then the main menu (log: frame 1 594). In the scripted run the game lasted until about
  frame 1 950.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | steer the plane sideways; it turns to face the direction *(observed)* |
| A, B, Up, Down | effect not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play → GAME OVER → main menu *(observed)*. Reaching 040 was not achieved.

## Graphics

*(observed)* A close-up of a light brick tower against a blue sky with clouds, dark red brick
ledges with a 3D edge, a yellow-green paper plane with a shadow.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 120–200 sample starts per 500 frames during play.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 1; the six-state level frame shared with Elvish Boy, Forest Adventure, Magnet Boy and
Highway Racing)*

| Routine or RAM | Address | Role |
|---|---|---|
| `paperplanes_main` / `paperplanes_init` | 0x0CBEDE / 0x0CBF0C | per-frame handler / set-up on entry |
| `paperplanes_run_state` | 0x0CBF71 | state switch (table 0xB101) |
| `paperplanes_setup_level` / `paperplanes_level_intro` | 0x0CBBAA / 0x0C171E | states 0 and 1 |
| `paperplanes_read_keys` | 0x0CA8B7 | state 2: D-pad and buttons |
| `paperplanes_game_over_exit` | 0x0C17C3 | state 3: GAME OVER → menu |
| `paperplanes_level_clear` / `paperplanes_all_clear_exit` | 0x0C1858 / 0x0C18D0 | states 4 and 5 |
| [0x1600] / [0x1602] | RAM | state 0–5 / level |

## Open questions

- What the counter counts exactly, and whether the descent speed can be changed. Reaching the
  goal should give the level-clear banner and the next level (states 4 and 5 exist *(code)*)
  *(inferred)*; the level count was not read.
