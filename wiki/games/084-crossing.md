# Crossing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 84 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 9 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 84` |

A frog crossing game: the frog starts on a stone bank at the bottom and must cross a busy road and
then a river of floating logs to reach the grassy bank at the top *(observed)*.

Program 0x13 is shared with 13 other games: [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), On Fire, [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 84 at 0x0C3C3D calls **`crossing_main` (0x04C35A)**, then `menu_draw_battery`, sets
  0x1FEE and 0x1FEF (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 184 at 0x0C3C4E runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **TIME 99** counting down at the top centre; frog icons (lives, three) at the bottom left
  and five star icons at the bottom right.
- The road has three lanes of cars and ambulances moving at different speeds and directions.
- Above the road a strip of lily pads and orange turtle shells, then the river with logs, some
  carrying small frogs or leaves, then the far bank with grass and a purple flower.
- The clock runs at about real time (99 at frame 100, 59 at frame 2600).
- No crossing was completed in the scripted runs, so the meaning of the five stars (homes
  reached?) was not seen.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to jump, and the aim as getting the frog safely to the
other side.

## Controls

| Button | Action |
|--------|--------|
| Up | hop forward one lane per press *(observed: three presses, three hops)* |
| Left / Right | hop sideways *(observed for Right)* |
| Down | hop back *(inferred)* |
| A | no visible effect *(observed, one press)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No round end or game over was reached.

## Graphics

*(observed)* A wide river of bright blue water with log sprites, a dark road with dotted lane
lines, brick banks; small vehicle sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 84 -f 2700`)* 82–109 sample starts per 300 frames over
the whole run (84, 83, 87, 103, 109, 95, 92, 82, 88): the music keeps going. An earlier emulator
build lost the music when a song looped, at about frame 1800 here; that is fixed
([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1E7AFF, 0x1E0A4F, 0x1B5C93.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).

## Open questions

- Do the stars count homes reached? What does A do?
