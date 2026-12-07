# Climbing Expert

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 94 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 10 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 94` |

A climbing game: a climber goes up green vines on the front of a tall building, picking up coins
and avoiding things that fall or fly past *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Follow Me](095-follow-me.md), On Fire, [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 94 at 0x0C3D09 calls **`climbingexpert_main` (0x068DA9)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 194 at 0x0C3D17 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: **SCORE 0000**, **TIME 01:10** counting down and **LEVEL 01** in three boxes
  at the top.
- The building front has arched windows with flower boxes and three vertical vines. The view
  scrolls upwards as the climber climbs.
- Columns of gold coins hang beside the vines. The score rose 0 → 50 → 80 → 110 → 130 → 140 by
  frame 1600 (steps of 10 and more).
- Hazards seen: white birds flying across, a black bomb falling, and an orange arrow marker at
  the top edge before something drops (*inferred*: a warning).
- The clock runs at about real time (01:10 at frame 200, 00:31 at frame 2600). No level end or
  game over was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and describes climbing each level to the top floor within a
time limit.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move to the next vine *(observed: Left moved the climber to the left vine)* |
| Up | climb *(inferred)* |
| A, B | not determined |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*.

## Graphics

*(observed)* A cream-coloured facade with pink frames and windows, purple night sky at the left
edge, green vines; small sprites for the climber, coins, birds and pots.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 93–106 sample starts per 300 frames throughout. Most
started waves: 0x1C18EF, 0x1E0DB5, 0x1BA053.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).

## Open questions

- What is at the top of the building, and what happens when the climber is hit?
