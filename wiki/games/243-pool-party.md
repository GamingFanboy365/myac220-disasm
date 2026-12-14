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

### Rules

*(code, bank 2, sixth pass)*

- **Rounds.** [0x1602] counts rounds up to 10. Each round takes one of nine patterns at random
  (rand mod 9) from the table at 0x9C62 (`poolparty_next_round` 0x03B956; that the patterns are ring
  layouts is *(inferred)*). Between rounds a banner shows for 50 frames with sfx 0x59
  (`poolparty_round_banner` 0x03DA14).
- **Jumping.** A, newly pressed while no child is in the air, makes the waiting child jump from
  deck slot [0x1627], which steps through 0–5 (`poolparty_jump_key` 0x03C55C). The HUD shows
  SUCCEED [0x1603] and SCORE [0x1604] (`poolparty_draw_hud` 0x03EBAE).
- **Landing** *(seventh pass, corrected in the tenth)*. A child that lands on a float adds one to
  SUCCEED and raises SCORE, with sfx 0x5A and a reaction from the kangaroo DJ (landing branch at
  0x03C730); a miss drops the child into the water (`poolparty_update_jumper` 0x03C5EA). An
  earlier note also gave the landing a pop-up; there is none: the routine taken for it,
  `poolparty_draw_splash` (0x03E3AB, called at 0x03C753), is the white splash (sprite 0x51) of a
  miss, drawn while the child's fall tick is 0x29–0x36 *(code)*. *(observed)* One landed jump gave
  SUCCEED 001 and SCORE 00020; in a `-c 243` run with A at frame 400 the child landed on a tub
  (SUCCEED written at frame 441) and frames 432–484 show the HUD change and the child waving, but
  no pop-up. The splash of a miss was seen in frames 514–526 of another run.
- **Tipping floats** *(tenth pass)*. At each jump, every float of the round's pattern (turtle,
  tubs) whose x at the moment the child lands will fall in 0x88–0x9F or 0xB5–0xCC is marked to tip
  over (`poolparty_mark_tipping_floats` 0x03E2B3); it then rolls over (ticks 0x28–0x3C) and leaves
  the pattern (`poolparty_animate_tipping_floats` 0x03DA60) *(code; observed: a tub turns over as
  the child falls in, frames 514–538)*. The game is over when none of the five children is left
  (`poolparty_check_game_over` 0x03D93B).
- **States** [0x1601] (through the table at 0x9D55): −1 GAME OVER banner (150 frames, sfx 0x0F),
  1 play, 2 set-up, 3 READY ! (150 frames), 4 a second banner with sfx 0x59 (*inferred*: a "go"
  sign), 5 results keys, 6 results board.
- **Results table.** Kept in RAM only: scores at 0x1676 and children at 0x167B, five rows. Each
  time the game is entered, rows 0–3 are made up afresh with rand mod 20 children and 10 points
  each, then sorted by score (`poolparty_preset_results` 0x03E5D1, `poolparty_sort_results`
  0x03E60F). After a game the player's row replaces the row at the player's rank and is
  highlighted (`poolparty_rank_player` 0x03E757). Nothing is saved *(inferred: no write outside
  RAM was found)*. This explains the 14, 7 and 1 children with 140, 70 and 10 points seen above.
- **Results keys.** Left picks RESTART, Right EXIT (sfx 0x05), A confirms (sfx 0x01): RESTART
  starts a new game (state 2), EXIT leaves through catalog 343 (catalog + 100)
  (`poolparty_results_keys` 0x03E507). EXIT is selected when the board appears.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and A to jump, and describes two groups of eight children; each
child keeps jumping between rings until it falls into the water, and more rings mean a higher
score.

## Controls

| Button | Action |
|--------|--------|
| A | the next child in the queue jumps towards the water *(observed: A at frames 320 and 500, each followed by a jump; both children missed and splashed in)* |
| Left / Right | on the RESULTS board: RESTART / EXIT *(code, 0x03E507)*; in play not read by the jump code *(code)* |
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

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). The results table is made up afresh each time the
game is entered and kept only in RAM *(code)*.

## Notes for ports

- Logic every frame (wait argument 1).
- A results table with five ranks.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `poolparty_main` / `poolparty_init` | 0x03B894 / 0x03B8F2 | per-frame handler / entry |
| `poolparty_setup` | 0x03B9BC | state 2: pool, queue, HUD, first round |
| `poolparty_next_round` / `poolparty_round_banner` | 0x03B956 / 0x03DA14 | ten rounds, nine patterns |
| `poolparty_ready_banner` / `poolparty_go_banner` | 0x03BB1B / 0x03BB7D | states 3 / 4 |
| `poolparty_play` / `poolparty_jump_key` | 0x03D31D / 0x03C55C | state 1; A makes a child jump |
| `poolparty_draw_hud` | 0x03EBAE | SUCCEED and SCORE |
| `poolparty_game_over_banner` | 0x03D9A4 | state −1 |
| `poolparty_preset_results` / `poolparty_sort_results` / `poolparty_rank_player` | 0x03E5D1 / 0x03E60F / 0x03E757 | the RESULTS table |
| `poolparty_results_setup` / `poolparty_results_keys` | 0x03E448 / 0x03E507 | states 6 / 5 |
| `poolparty_launch_jump` / `poolparty_update_jumper` | 0x03D453 / 0x03C5EA | the jump / landing: SUCCEED and SCORE, or into the water |
| `poolparty_draw_splash` | 0x03E3AB | white splash of a miss (not a landing pop-up) |
| `poolparty_mark_tipping_floats` / `poolparty_animate_tipping_floats` | 0x03E2B3 / 0x03DA60 | floats in two x bands at landing time tip over and leave |
| `poolparty_check_game_over` | 0x03D93B | no child left → GAME OVER |
| `poolparty_animate_dj` / `poolparty_dj_react` | 0x03BC41 / 0x03BC93 | the kangaroo DJ |
| `poolparty_move_rings` | 0x03BCE3 | the floating rings and tubs drift |
| `poolparty_draw_queue` / `poolparty_update_queue` | 0x03BD41 / 0x03BF1F | children waiting on the deck |
| [0x1601] / [0x1602] | RAM | state / round |
| [0x1603] / [0x1604] | RAM | children who succeeded / score |
| 0x1676 / 0x167B | RAM | results scores / children, five rows |

## Open questions

- What exactly scores in play, and what ends the game (all children used?).
- (Answered: the results table is in RAM, rows 0–3 made up at random on entry *(code)*.)
