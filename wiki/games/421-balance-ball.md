# Balance Ball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 421 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → SPORT, entry 18 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 421` |

A tilting-board maze: a silver ball rolls on a wooden board with raised walls, and the player
tilts the board to steer it *(observed)*.

Program 0x51 is shared with 9 other games: Air Defense, [Balloon Archer](422-balloon-archer.md), Bubble Shooter, Button Jumper, Colorful Box, [Dudu Rush](426-dudu-rush.md), Earn Stars, [Earth Shaker](428-earth-shaker.md), Cylinders. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 421 at 0x08FB87 calls **`balanceball_main` (0x03AD92)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 521 at 0x08FB95 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". No other HUD. The board is light wood inside a thick wooden frame; a single
  inner wall forms an upside-down L, splitting off a corridor at the bottom left. A dark round
  hole sits in the bottom left corner. The ball starts just right of the corridor's inner wall.
- The ball rolls with momentum: after Right it rolled to the right wall, after Up it rolled to
  the top right corner, after Down it came back to the bottom right.
- The ball never reached the hole in the scripted run, so whether the hole is the goal or a trap
  was not seen. Its position at the end of the walled corridor suggests it is the goal
  *(inferred)*.
- *(code, bank 5)* The D-pad pushes the ball: Left/Right add −0x200 / +0x200 to the x speed for
  each frame held, Up/Down the same to the y speed (`balanceball_read_dpad` 0x03BFD2).
- *(code)* Each level also has a fixed slope (angles [0x1629]/[0x162A], capped at 45 degrees) that
  pulls the ball, at most 0x200 per step on each axis (`balanceball_x_slope_pull` 0x03CD14,
  `balanceball_y_slope_pull` 0x03CDBA).
- *(code)* The board is built from segments of three types (`balanceball_check_segments`
  0x03C64E): walls, off which the ball bounces with its speed across the wall reversed and cut
  (sfx 0x0D) (`balanceball_wall_bounce` 0x03CF37); edges, past which the ball falls (state 2)
  (`balanceball_ball_over_edge` 0x03C77D); and switch segments which, when touched, turn into
  edges or swap which group of segments is active (`balanceball_toggle_group` 0x03C86E). So a
  fall (state 2) comes from passing an edge segment as well as from the hole test.
- **Near silence**: 0–12 sample starts per 300 frames in 2 700 frames (wave 0x0B43FD 29 times).
  The game never starts music (see Sound).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to steer the ball, and the aim as bringing it to the destination past
the obstacles on the way.

## Controls

| Button | Action |
|--------|--------|
| D-pad | tilt the board / push the ball *(observed for Right, Up, Down, Left)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*.

From the code *(bank 5)*: the state [0x1600] is 0 level set-up, 100 LEVEL banner (86 frames), 1
ball rolling, 2 ball falls into a hole (sound 10, back to the start, state 1 again), 101 ball sinks
into the goal (sound 12, next level) and 1000 exit to the menu. There are **18 levels**: when the
level [0x1602] is past 17 the banner state shows an ending picture (sprite 0x28) instead and the
game returns to the menu (`balanceball_level_banner` 0x03AB85). There is no game over: a fall
only restarts the ball (`balanceball_ball_fall` 0x03AE33).

## Graphics

*(observed)* A wood-grain board with shaded grooves for the walls, a glossy silver ball sprite,
and a dark hole with a small marker.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* See above. Rerun with the current build (with the song-loop
fix, [docs/spu.md](../../docs/spu.md) §7): 0 starts in 2 700 frames without input; 0–1 per 300
frames (wave 0x0B43FD 5 times, nothing else) with A at frame 200 and a D-pad hold of 60 frames
every 200 frames. With `MYAC_SPU_TRACE=2` the beat counter is never enabled (0x7B84 and 0x7B85 are
only written 0x0000), so the music driver never runs *(observed)*: no music by design, only
single effects *(inferred)*.

## Unused content

**A + B ignores holes and the goal** *(code, bank 5)*: `balanceball_tile_check` (0x03C45B)
returns "nothing here" at once while A and B are both held, so neither the fall nor the goal can
start. The branch was seen to run with A+B held *(observed, emulator)*, but a scripted roll onto
a hole set off no fall even without A+B, so the visible effect is not shown yet. Nothing on
screen mentions it: probably a developer shortcut *(inferred)*. See [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every second frame (wait argument 2).
- The ball keeps its speed after the button is released (momentum) *(observed)*. Its position is
  32-bit (x [0x1633]/[0x1634], y [0x1635]/[0x1636]), moved by the speeds [0x1819]/[0x181A] with a
  32-bit arithmetic shift as scaling *(code, `balanceball_update_ball` 0x03C044)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `balanceball_main` | 0x03AD92 | per-frame handler |
| `balanceball_level_setup` | 0x03B0C4 | state 0: board, walls |
| `balanceball_level_banner` | 0x03AB85 | state 100; ending after level 18 |
| `balanceball_update_ball` | 0x03C044 | state 1: movement and walls |
| `balanceball_read_dpad` | 0x03BFD2 | D-pad: ±0x200 speed per frame |
| `balanceball_x_slope_pull` / `balanceball_y_slope_pull` | 0x03CD14 / 0x03CDBA | the level's slope |
| `balanceball_check_segments` | 0x03C64E | walls, edges and switches |
| `balanceball_wall_bounce` / `balanceball_ball_over_edge` / `balanceball_toggle_group` | 0x03CF37 / 0x03C77D / 0x03C86E | bounce / fall past an edge / swap segment groups |
| [0x1629]/[0x162A] | RAM | slope angles x/y |
| `balanceball_ball_fall` | 0x03AE33 | state 2: trap hole |
| `balanceball_ball_goal` | 0x03D3B3 | state 101: goal hole |
| [0x1600] | RAM | state (0, 1, 2, 100, 101, 1000) |
| [0x1602] | RAM | level, 0-based (18 levels) |
| [0x1603] | RAM | fade request (0x5A in, 0x5B out) |
| [0x1633]–[0x1636] | RAM | ball x/y, 32 bits each |
| [0x1819]/[0x181A] | RAM | ball speeds |

## Open questions

- Which hole on level 1 is which: the code has both trap holes (state 2) and a goal hole (state
  101) *(code; the trap/goal reading is inferred from the sounds)*.
