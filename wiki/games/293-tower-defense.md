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
  pointer. B on this screen went straight back to the main menu (frame 860 in the log).
- Earlier play read the A presses that did nothing as presses too near the thumbnail's edge. The
  code shows a **two-press** choice: the first A inside a thumbnail selects that map (red frame),
  and a second A on the selected map starts it (`towerdefense_select_map` 0x06E77B) *(code,
  bank 3)*. The hit boxes are 0x74 × 0x58 pixels from (0x1D, 0x5C), the second 0x91 to the right.
- The grass map: a tan dirt path winds across a green field with trees, starting at the left edge.
  HUD across the top: **LEVEL 01**, **LIFE 09**, **SCORE 0000** and **$ 0080**.
- Along the bottom is a build bar: a blue **START** button and eight tower icons (a wooden tower,
  a pot, a barrel cannon and others; the dearer ones are drawn greyed out).
- No wave was started and no tower was placed in the runs, so enemies, prices and damage were not
  seen.
- *(code)* Each enemy that reaches the end of the path costs one LIFE; LIFE is kept in 0–99, and at
  0 a game-over message ends the game (`towerdefense_add_life` 0x06B21D,
  `towerdefense_move_enemies` 0x06BD2A). After a level-clear message the next level's waves and
  money are loaded.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove pointer *(observed)* |
| A | on SELECT MAP: first press selects a map, second press starts it *(code)*; in play: use the build bar, a placed tower or the map under the pointer *(code, `towerdefense_handle_pointer` 0x06B3C3)* |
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

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `towerdefense_main` / `towerdefense_init` | 0x06EAB9 / 0x06EA41 | per-frame handler (table 0x06D79A) / set-up on entry (music 0x16) |
| `towerdefense_transition` | 0x06E9B6 | screen transitions; 3 = leave |
| `towerdefense_map_select_setup` / `towerdefense_select_map` | 0x06AF20 / 0x06E77B | SELECT MAP: first A selects, second A starts |
| `towerdefense_game_setup` / `towerdefense_next_level` | 0x06AECD / 0x06AAA8 | object pools, path, level data, money |
| `towerdefense_read_keys` / `towerdefense_handle_pointer` | 0x06B42A / 0x06B3C3 | A on build bar, tower or map |
| `towerdefense_move_enemies` | 0x06BD2A | enemies along the path; at the end LIFE − 1 |
| `towerdefense_add_life` | 0x06B21D | LIFE 0–99; at 0 game over |
| `towerdefense_update_message` | 0x06E638 | LEVEL nn, level clear, end messages |
| `towerdefense_draw_play` | 0x06E715 | map, enemies, towers, shots, HUD |
| [0x1600] / [0x1601] | RAM | state 0–4 / screen transition |
| [0x1603] / [0x1604] | RAM | level / chosen map (0/1) |
| [0x161D] | RAM | LIFE (0–99) |
| [0x1610] / [0x1611] | RAM | message / its timer |
| 0x1624 / [0x1648] | RAM | pointer record / enemy list head |

## Open questions

- Tower list, prices and effects; number of waves and levels; what the snow map changes. (The
  level count was not read from the code; message 3 is probably "all levels done" *(inferred)*.)
