# Tower Defense (TOWER DEFENSE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 293 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → VENTURE, entry 19 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 293` |

A tower-defence game: the player buys towers and places them beside a winding path. The screens
match the usual description of the genre (defences placed along a path that enemies follow;
checked with a web search: [Wikipedia, "Tower defense"](https://en.wikipedia.org/wiki/Tower_defense)).
Program 0x32 also runs the carousel's [Ice Hockey](029-ice-hockey.md) and
[Curling](030-curling.md), [City Battle](292-city-battle.md), the hidden
[Crazy Tank](290-crazy-tank.md), and Jumping Ball, Mad Ball, Glide Object and Submarine.

Code entry points *(code, bank 3)*: case 293 of the program's main switch, at 0x0B3D5D, calls
**`towerdefense_main` (0x06EAB9)**, then the frame wait with argument 2 (call at 0x0B3D6C). The
game keeps its state number in RAM 0x1600; on the map screen it reads key slot 7 at 0x06EB15 and,
when it is newly pressed, sets RAM 0x1601 to 3, which leads to the exit *(code)*.

## Gameplay

*(observed)*

- **SELECT MAP**: two map thumbnails, a green grass map (framed in red when chosen) and a snowy
  map, and a white glove pointer that moves freely with the D-pad. A starts the map under the
  pointer. The pointer has to be well inside the thumbnail: several A presses near its edge did
  nothing. B on this screen went straight back to the main menu (frame 860 in the log).
- The grass map: a tan dirt path winds across a green field with trees, starting at the left edge.
  HUD across the top: **LEVEL 01**, **LIFE 09**, **SCORE 0000** and **$ 0080**.
- Along the bottom is a build bar: a blue **START** button and eight tower icons (a wooden tower,
  a pot, a barrel cannon and others; the dearer ones are drawn greyed out).
- No wave was started and no tower was placed in the runs, so enemies, prices and damage were not
  seen.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove pointer *(observed)* |
| A | choose (start the map under the pointer) *(observed)* |
| B | on SELECT MAP: back to the main menu *(observed)* |
| Back (port C bit 11) | no pause box appeared on SELECT MAP *(observed)*; in play not tried |

The game reads key slots 0–3 (directions), 6 and 7 *(code: e.g. 0x06B444–0x06B46C)*. In the
game banks' key scan, slots 6 and 7 are second copies of A and B (the scan at 0x0B4CF0–0x0B4D02 in
bank 3 fills them from the same key codes as slots 4 and 5) *(code)*.

## Screens and modes

SELECT MAP → map *(observed)*. The second (snow) map, waves, and the end of a level were not
reached.

## Graphics

*(observed)* Top-down: a grass field with a faint square grid, a cobbled dirt path, trees and
rocks; a stone-framed HUD strip at the top and a wooden build bar at the bottom.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 90 sample starts per 500 frames on SELECT MAP, going
on until about frame 2 500 when idle.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- Key slots 6/7 (not 4/5) are the ones this game uses for A/B *(code)*.

## Open questions

- Tower list, prices and effects; number of waves and levels; what the snow map changes.
