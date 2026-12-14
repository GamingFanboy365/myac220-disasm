# Shudu (SHUDU)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 13 |
| Program ID | 0x02 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → PUZZLE, entry 1 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 13` |

A number-placement puzzle on a 9×9 grid split into 3×3 boxes, with some digits given. The
layout is that of Sudoku, where every row, column and 3×3 box must hold each digit 1–9 once
(checked with a web search: [Wikipedia, "Sudoku"](https://en.wikipedia.org/wiki/Sudoku)); the
completion rule itself was not reached in the emulator. Program 0x02 also runs
[Tennis](010-tennis.md), [Golf](012-golf.md), [Move Box](014-move-box.md), 100 Floor,
[Benthal Jewel](017-benthal-jewel.md) and [Linking Pet](018-linking-pet.md).

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 13 to 0x0A168E,
which calls **`shudu_main` (0x06FFAE)**, then the battery icon routine, sets 0x1FED/0x1FEE/0x1FEF,
then calls the frame wait 0x0A6E50 with argument 1 (call at 0x0A169D): logic every frame.

## Gameplay

*(observed)*

- **CHOOSE DIFFICULTY**: EASY, NORMAL, HARD, EXPERT (pill buttons on a yellow star pattern).
- **DO YOU WANT TO OPEN HINTS?** YES / NO.
- The board appears with "START" over it. Left panel: two labels reading "SENCA" and "SHUDU"
  (meaning of the first not determined), **TIME 00:00:00** counting up, and a 3×3 **HINTS** box.
  A column of digits 1–9 runs down the right edge.
- With hints on, moving the cursor to an empty cell fills the HINTS box with the digits that
  could still go there (for example "4 6 8", or "1 4 6 7 8"). On a given digit the box is empty.
- Pressing A on an empty cell moves a highlight into the digit column; Down steps through the
  digits and A writes the chosen digit into the cell. Player digits are drawn dark, the given
  ones white.
- The clock runs at about real time (00:00:27 about 1 650 frames after START).
- B on a digit the player wrote **erases** it *(observed: on EASY, cursor moved Right twice to the
  empty cell at row 1, column 3; A at frame 600 opened the digit column, A at 650 wrote 1 (grid
  word 0x1666 = 1, cell kind 0x16B7 = 1), B at 700 cleared both to 0 and the cell was empty
  again)*.

### Rules

*(code, bank 0, fourth pass)*

- **Puzzles:** each difficulty (EASY, NORMAL, HARD, EXPERT = [0x1602] 0–3) has a table of 100
  puzzles; a new grid takes one at random (rand(100)) and unpacks its 81 digits, stored as 4-bit
  values in 21 words, 0 = empty (`shudu_load_puzzle` 0x0791F8). Every non-zero digit becomes a given
  cell (`shudu_mark_givens` 0x079FD2). How the four tables differ (number of givens) was not
  counted.
- **Writing and erasing:** A on a cell that is not given opens the digit column (sfx 0x41); Up/Down
  choose 1–9 with wrap, A writes the digit (sfx 0x3F), B closes the column (`shudu_digit_input`
  0x078FB4). On the board, B on a player digit erases it (sfx 0x40); on a given digit or an empty
  cell B does nothing (`shudu_board_input` 0x078E06).
- **Clashes:** after each write the row, column and 3×3 box of the cell are searched for the same
  digit, and both cells of each clash are listed (`shudu_find_conflicts` 0x078825); listed cells
  blink in another colour (`shudu_blink_conflicts` 0x0900D9) until the clash is gone.
- **Finishing:** with no clashes and no empty cell the grid is complete
  (`shudu_check_complete` 0x078BC0); a banner shows, then a screen with two buttons: one starts a
  new grid of the same difficulty, the other goes back to the difficulty choice
  (`shudu_finished_input` 0x078D91; which label is which is *inferred*).
- **Hints:** the HINTS box lists the digits not yet used in the cursor cell's row, column and box
  (`shudu_draw_hints_box` 0x090794), as observed.
- **Clock:** TIME hh:mm:ss counts up to 99 hours (`shudu_clock_tick` 0x0791B4).
- **Leaving:** B on the difficulty screen leaves to the menu; B on the hints question goes back to
  the difficulty screen (`shudu_difficulty_input` 0x078C82, `shudu_hints_input` 0x078D0B).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cell cursor; in the digit column, Down/Up choose the digit *(observed)* |
| A | on an empty cell (or a player digit): open the digit column; there: write the digit *(observed)*. On a given digit: nothing *(observed; code)* |
| B | on a player digit: erase it *(observed)*; on a given digit or an empty cell: nothing *(observed)*; in the digit column: close it; on the difficulty screen: leave to the menu; on the hints question: back *(code)* |
| Back | the shared "paused" box (resume / exit) *(observed)* |

## Screens and modes

Difficulty → hints question → play *(observed)*. Only EASY with hints on was played. A finished
grid and the screen after it were not reached in play; in code: complete banner → a two-button
screen (new grid / difficulty choice) *(code)*. [0x1600] is the screen: 0 difficulty, 1 play, 2
after a finished grid, 3 hints question (table 0xBD3E).

## Graphics

*(observed)* A grassy board with flower borders, yellow lines between the 3×3 boxes, white
grid digits in a squared pixel font; a magenta frame for the cursor; light-blue hint panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, generic run of 2 400 frames)* 27–55 sample starts per 300
frames throughout play, 13 distinct waves: a tune that keeps going. No sample starts while the
pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Runs in the menu bank with a 1-frame wait *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `shudu_main` | 0x06FFAE | per-frame handler (screen 13) |
| `shudu_init` | 0x0A6BF6 | system_init, clears sprites, both text maps and palettes |
| `shudu_difficulty_input` / `shudu_hints_input` | 0x078C82 / 0x078D0B | difficulty (B leaves); hints yes/no |
| `shudu_load_puzzle` / `shudu_mark_givens` | 0x0791F8 / 0x079FD2 | random puzzle of 100; given cells |
| `shudu_board_input` / `shudu_digit_input` | 0x078E06 / 0x078FB4 | cursor, open column, B erases; choose and write |
| `shudu_find_conflicts` / `shudu_blink_conflicts` | 0x078825 / 0x0900D9 | clash list; blinking cells |
| `shudu_check_complete` / `shudu_finished_input` | 0x078BC0 / 0x078D91 | grid complete; new grid or difficulty |
| `shudu_clock_tick` / `shudu_draw_hints_box` | 0x0791B4 / 0x090794 | clock to 99 h; hint digits |
| [0x1600] / [0x1602] / [0x1604] | RAM | screen / difficulty 0–3 / hints on |
| 0x1664 / 0x16B5 | RAM | 9×9 digits / cell kind (0x0A given, 1 player, 0 empty) |

## Open questions

- What "SENCA" means; how the four difficulties differ (number of givens?).
- (Answered: B erases a player digit; clashing digits blink; a complete grid gives a banner and a
  choice of new grid or difficulty *(code)*.)
