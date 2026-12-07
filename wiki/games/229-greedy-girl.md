# Greedy Girl

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 229 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 13 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 229` |

A game on an open checkered floor: a girl walks on her own in the direction last
pressed, picking up food while a white creature roams the field *(observed)*.

Program 0x41 is shared with 16 other games: Cake Party, Cartoon Puzzle, Good Fisherman, Jumping Eggs, [Motocross](220-motocross.md), Open Gold Box, [Seize Jewelry](222-seize-jewelry.md), Super Brick, X Training, Super Porter, Gas Station, Super Pizza, [Dodgeball](228-dodgeball.md), Panda Labyrinth, [Beach Volleyball](231-beach-volleyball.md), Cake Store. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 229 at 0x08E47B calls **`greedygirl_main` (0x092557)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 329 at 0x08E489 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". A stone panel at the left shows the girl's portrait with **×5** lives, **SCORE
  0000** and **GOAL 0300**.
- The field is an orange checkerboard inside a brown border. On it: a green cucumber-shaped
  creature that hops about, a blue round item, a green bush-like block, and a large white
  glove-like creature.
- The girl keeps walking without input (she moved down by herself from frame 200 to 380 in one
  run) and changes direction when the D-pad is pressed.
- Lives went 5 → 4 → 3 → 2 → 1 → 0 at about frames 600, 1200, 1600, 2000 and 2350 in the generic
  run, with the score still 0. "GAME OVER" followed, and the game left to the menu at frame 2540
  (`-c 229`).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and calls the game similar to the classic Snake game: each item
eaten adds to a tail that the player must keep clear of. No tail was seen in the emulator,
because nothing was eaten.

## Controls

| Button | Action |
|--------|--------|
| D-pad | change walking direction *(observed for Right; Up less clearly)* |
| A, B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER → menu *(observed)*.

## Graphics

*(observed)* A flat orange checkerboard, a grey stone side panel with teal number boxes, small
cartoon sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 91–110 sample starts per 300 frames throughout. Most started
waves: 0x163E93, 0x16ACE9, 0x166309.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).
- After GAME OVER the game exits on its own.

## Open questions

- What costs a life (the border, the white creature, the tail?) and what scores the points
  towards GOAL 300?
