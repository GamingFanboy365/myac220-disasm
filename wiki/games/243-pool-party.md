# Pool Party

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 243 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → ACTION, entry 16 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 243` |

A pool game: children line up on the poolside and jump from one floating ring to the next as the
rings drift across the water *(observed)*.

Program 0x21 is shared with 13 other games: Homeward Journey, Bubble Destroyer, [Hare Fighter](033-hare-fighter.md), Balloon Shooting, Parking Lot, Dogs, Maze Combination, Precipice, Monkeys, Minibee, Rolling Box, Cartoon Match, Pirate Landing. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 243 at 0x080384 calls **`poolparty_main` (0x03B894)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame.
- The twin case 343 at 0x080392 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "READY !". HUD: **SUCCEED 000** at the top left and **SCORE 00000** at the top right.
- The pool is seen at a slant. On the deck a queue of children waits beside a kangaroo playing
  records at a DJ table. Swim rings, a green turtle float and white tubs drift across the water.
- A child jumps in; one who misses a ring ends up in the water.
- "GAME OVER" came at about frame 1700 with SUCCEED still 000, followed by a **RESULTS** table:
  RANK 1–5 with WINS (people) and SCORE columns, and **RESTART** / **EXIT** buttons. The stored
  table held 14, 7 and 1 people with 140, 70 and 10 points, i.e. 10 points per child *(observed
  values; inferred rate)*.
- A press of A on the results screen left to the menu (frame 1868, `-c 243`); EXIT was the
  highlighted button.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and A to jump, and describes two groups of eight children; each
child keeps jumping between rings until it falls into the water, and more rings mean a higher
score.

## Controls

| Button | Action |
|--------|--------|
| A | the next child in the queue jumps towards the water *(observed: A at frames 320 and 500, each followed by a jump; both children missed and splashed in)* |
| Left / Right | aim or move *(from the Denver overview; not checked)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

READY ! → play → GAME OVER → RESULTS (RESTART / EXIT) → menu *(observed)*.

## Graphics

*(observed)* An outdoor pool with tiled deck and bright blue water, a ladder, coloured swim
rings; a five-row results board on a white panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 88–113 sample starts per 300 frames while the game ran.
Wave 0x12EBFF started most often (210 times).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). Whether the results table is saved across power cycles was not
checked.

## Notes for ports

- Logic every frame (wait argument 1).
- A results table with five ranks.

### Code map

*(code, bank 2)* Only the handler `poolparty_main` (0x03B894) is named so far; the symbol file has no routine
or RAM notes for this game yet.

## Open questions

- Where is the results table kept, and is it preset?
