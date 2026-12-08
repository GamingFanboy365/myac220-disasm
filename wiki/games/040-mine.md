# Mine (MINE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 40 |
| Program ID | 0x01 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → PUZZLE, entry 5 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 40` |

A mine-clearing puzzle: uncover the squares of a hidden minefield; numbers give the count of
neighbouring mines, and uncovering a mine ends the game *(observed)*. This is the Minesweeper
scheme (checked with a web search:
[Wikipedia, "Minesweeper (video game)"](https://en.wikipedia.org/wiki/Minesweeper_(video_game)));
no link between the two was checked. Program 0x01 also runs [Boxing](045-boxing.md),
[Black Jack](039-black-jack.md) and [Find Fault](038-find-fault.md).

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 40 to 0x0A18C7,
which calls **`mine_main` (0x0A7416)**, then the battery icon routine, sets 0x1FEE, and calls the
frame wait 0x0A6E50 with argument 2 (call at 0x0A18D0): logic every second frame.

## Gameplay

*(observed)*

- Title menu on a navy panel: **NEW GAME**, **RECORDS**. Then **DIFFICULTY**: EASY, NORMAL
  (preselected), HARD.
- NORMAL: a 16 × 16 field of green tiles. Top bar: a bomb icon with the mines left (**040**), a
  smiley face in the middle, a clock icon with seconds counting up (**001**…; about real time,
  29 at frame 2 100 of the generic run).
- A uncovers a square. A blank square opens a whole region with numbered edges (blue 1, green
  2, red 3).
- B puts a small red flag on the square; the mine counter drops by one (040 → 039). A on a
  flagged square did nothing.
- Uncovering a mine ends the game: every mine is shown, the wrongly flagged square gets a red
  cross, the smiley changes face, the clock stops and **GAME OVER** blinks over the field.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the square cursor; menu selection *(observed)* |
| A | uncover; confirm in menus *(observed)* |
| B | place a flag *(observed; removing a flag not tried)*; in menus, back (title → leave the game) *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

NEW GAME / RECORDS → DIFFICULTY → play → GAME OVER *(observed)*. RECORDS, EASY, HARD, a
won game and what follows GAME OVER were not visited in play. From the code *(bank 0)*:

- The game state [0x1601] is 0 menus (title, difficulty, records by [0x17B9]), 3 new board, 4
  play, 5 won, 6 lost, 8/9 after a won/lost game. After the game A deals a new board with the same
  difficulty and B returns to the menus (`mine_state_after_game` 0x08C1F4). On the title screen B
  leaves to the menu (`mine_menu_input` 0x05FDFD).
- The game is won when every mine is flagged and no square is left, or when no safe square is left
  (sound 0x12, smiley animation, message) (`mine_check_won` 0x08C4FF, `mine_state_won` 0x08C29E).
- Field size and mine count come from two tables indexed by the difficulty [0x17BB] (0–2): sizes at
  0x9A15/0x9A16, mines at 0x9A1B (`mine_new_board` 0x0A302C); the values were not read here.

## Graphics

*(observed)* A misty forest photo-like background with a wooden top bar (bomb, smiley, clock
plates); the field is drawn in leafy green tiles, opened squares in sand colour, mines as small
black bombs.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 84–99 sample starts per 300 frames, 16
distinct waves; none while the pause box was up. The game-over moment was not traced.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). The scan flagged an A + B check (0x08CED3, bank 0); it lights the
3 × 3 cells around the cursor *(observed)*, a "chord" control as in other minesweeper games.
That is an undocumented control, not unused content.

## Notes for ports

- Logic every second frame *(code: wait argument 2)*, and the clock adds one second every 30
  ticks, so it shows real seconds; it stops at 999 *(code, `mine_clock_update` 0x0A2CF7; observed)*.
- The D-pad cursor repeats every 5 ticks while held *(code, `mine_move_cursor` 0x08CF65)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `mine_main` | 0x0A7416 | per-frame handler (screen 40) |
| `mine_menu_draw` / `mine_menu_input` | 0x05FDCF / 0x05FDFD | state 0 menus |
| `mine_new_board` | 0x0A302C | state 3 |
| `mine_play_input` | 0x08D0B5 | state 4: cursor, A/B handling (0x08CEB0) |
| `mine_check_won` | 0x08C4FF | win test |
| `mine_state_won` / `mine_state_lost` | 0x08C29E / 0x08C333 | states 5 / 6 |
| `mine_clock_update` | 0x0A2CF7 | clock |
| [0x1601] | RAM | game state |
| [0x17B9] / [0x17BA] / [0x17BB] | RAM | menu screen / title cursor / difficulty 0–2 |
| [0x17AB] / [0x17AC] / [0x17AD] | RAM | mines left / squares / safe squares left |
| [0x17AF]/[0x17B0] | RAM | cursor x/y |
| [0x17B7] | RAM | clock (three 5-bit digits) |

## Open questions

- The field sizes and mine counts in the tables at 0x9A15 and 0x9A1B; what RECORDS stores (in
  RAM only, or kept?); whether the first uncovered square can be a mine.
