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

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).
- The ball keeps its speed after the button is released (momentum).

## Open questions

- Is the hole the goal? Are there other holes or obstacles in later levels?
