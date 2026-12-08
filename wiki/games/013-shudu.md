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

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cell cursor; in the digit column, Down/Up choose the digit *(observed)* |
| A | on an empty cell: open the digit column; there: write the digit *(observed)*. On a given digit: nothing seen |
| B | no effect seen (pressed with the cursor on a given digit and on an empty cell) *(observed)* |
| Back | the shared "paused" box (resume / exit) *(observed)* |

## Screens and modes

Difficulty → hints question → play *(observed)*. Only EASY with hints on was played. A finished
grid, a wrong entry check and any results screen were not reached.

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

## Open questions

- What "SENCA" means; how the four difficulties differ (number of givens?); what B does; what
  happens when the grid is complete or a digit conflicts.
