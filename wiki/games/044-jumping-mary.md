# Jumping Mary

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 44 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 2 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 44` |

A hopping game on a pyramid of cubes: Mary jumps from cube to cube, and each cube top she lands
on changes colour, while balls and creatures drop onto the pyramid from above *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), Pair Match, Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, [Elvish Boy](250-elvish-boy.md), Forest Adventure, [Japanese Sumo](260-japanese-sumo.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 44 at 0x0C3A98 calls **`jumpingmary_main` (0x0CBB0B)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 144 at 0x0C3AA6 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 01", then "START!". HUD: **LEVEL 01** at the top left, **SCORE 00000** at the top right,
  and a lives counter with Mary's head at the bottom left, starting at **×05**.
- The pyramid is built of grey cubes with blue tops, seven rows deep. Two yellow arrow pads float
  at the left and right edges of the pyramid.
- Mary floats down onto the top cube at about frame 480. A cube top she lands on turns yellow.
- Red mushrooms, orange pumpkin-faced balls and other figures drop in at the top and bounce down
  the pyramid. Lives went from ×05 to ×02 in 2 700 frames of scripted input; the score stayed at
  0, so the points for a cube or for a finished pyramid were not seen.
- No level was finished and no game over was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) describes the aim as escaping in a small space while watching the monsters' paths.

## Controls

| Button | Action |
|--------|--------|
| D-pad | hop to a neighbouring cube *(observed: Down and Left each moved Mary one row down the pyramid; the exact diagonal for each direction was not pinned down)* |
| Up | no effect before Mary has landed *(observed)*; in play not checked separately |
| A, B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 01 → START! → play *(observed)*. Level-clear and game-over screens were not reached.

## Graphics

*(observed)* A pink-and-white chequered background with hearts, light blue balloons drifting
upwards, an isometric cube pyramid, and small cartoon sprites. The HUD uses a multicoloured
outlined font.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 55–65 sample starts per 300 frames throughout; most started
waves 0x1E0DB5, 0x1BA053, 0x1E5897, 0x1AEAB7.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1).
- The yellow pads at the sides are probably lifts back to the top, as in other games of this
  kind *(inferred, not tested)*.

### Code map

*(code, bank 1)* `jumpingmary_main` (0x0CBB0B) is the per-frame handler; `jumpingmary_init`
(0x0CBAAA) runs `system_init` on entry. No other routine of this game has been named yet.

## Open questions

- Which direction moves to which diagonal, and what do A and B do?
- Points per cube, and what finishes a level (all tops yellow?).
