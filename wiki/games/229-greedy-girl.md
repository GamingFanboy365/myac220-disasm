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

- *(Tenth pass, code.)* The bushes are obstacles, not food: each of eight records becomes kind
  0x0C when rand(0x64) > 0x31, placed by the level (`greedygirl_place_obstacles` 0x071568)
  *(code; a bush observed)*.
- *(Eleventh pass, code.)* The tail segments follow the girl cell by cell, each taking the
  direction of the one ahead (`greedygirl_tail_follow` 0x0721B4). After a crash the round
  restarts after a pause set by [0x16D6] (`greedygirl_wait_restart` 0x08B34A).

## Controls

| Button | Action |
|--------|--------|
| D-pad | change walking direction *(observed for Right; Up less clearly)* |
| A, B | no visible effect *(observed)*; read but not used *(code, `greedygirl_steer` 0x0919A0)* |
| (reverse) | turning straight back is refused *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER → menu *(observed)*. In code there are **8 levels**; each starts with 5
lives and score 0, and the goals are 300, 700, 1 200, 1 800, 2 500, 3 300, 4 200 and 5 200
(`greedygirl_reset_round` 0x08ADCD). After level 8 an all-clear sign shows and the game returns
to the menu *(code)*.

## Graphics

*(observed)* A flat orange checkerboard, a grey stone side panel with teal number boxes, small
cartoon sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 91–110 sample starts per 300 frames throughout. Most started
waves: 0x163E93, 0x16ACE9, 0x166309.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- After GAME OVER the game exits on its own.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `greedygirl_main` / `greedygirl_init` | 0x092557 / 0x092585 | per-frame handler / set-up on entry (music 0x0E) |
| `greedygirl_states` | 0x0925FA | state switch on [0x1600] |
| `greedygirl_setup` / `greedygirl_reset_round` | 0x0714D9 / 0x08ADCD | new level: 5 lives, score 0, goal; after a crash: life − 1 |
| `greedygirl_level_banner` | 0x08A909 | state 1: level number |
| `greedygirl_read_keys` / `greedygirl_steer` | 0x091891 / 0x0919A0 | D-pad sets the direction; no reversing; A/B unused |
| `greedygirl_update_girl` / `greedygirl_move` | 0x08AF6E / 0x08AF9C | one cell every [0x16D6] frames; anything but empty or food crashes |
| `greedygirl_eat_food` | 0x0717F2 | tail + 1, +50 points; goal → level clear |
| `greedygirl_crash` | 0x08B2B3 | crash animation |
| `greedygirl_state_game_over` / `_level_clear` / `_all_clear` | 0x08A983 / 0x08A9FF / 0x08AA7C | states 3, 4, 5 |
| 0x1604 | RAM | grid, 15 columns (0 empty, 2 girl, 3 tail, 4 food) |
| [0x1603] | RAM | level 0–7 |
| [0x16DF] / [0x16E0] / [0x16E1] | RAM | lives (5) / score / goal |
| [0x16D4] / [0x16D5] / [0x16D0] | RAM | head row / column / direction |
| [0x16E3] | RAM | tail length |
| `greedygirl_place_obstacles` | 0x071568 | bush obstacles (kind 0x0C) per level |
| `greedygirl_tail_follow` / `greedygirl_wait_restart` | 0x0721B4 / 0x08B34A | tail segments copy the one ahead / pause before the round restarts |

## Open questions

- None left: the girl moves on her own, one cell at a time, and moving into anything but an empty
  cell or food (the border, her tail, a creature) costs a life; each food eaten adds a tail
  segment and **50 points** towards the GOAL (`greedygirl_move` 0x08AF9C, `greedygirl_eat_food`
  0x0717F2) *(code)*. Still open: which of the objects seen are food (the bushes are obstacles *(code)*).
