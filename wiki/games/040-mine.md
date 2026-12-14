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
- Field sizes: **EASY 9 × 9 with 10 mines**, **NORMAL 16 × 16 with 40**, **HARD 25 wide × 17 high
  with 99** *(observed: the mine counter showed 010 and 099 on new EASY and HARD boards, and the
  HARD field filled the screen width; code: mine counts 10/40/99 in `mine_init_hud` 0x0A2F10 and
  the table at 0x9A1B; the sizes 9/9, 16/16, 17/25 in the table at 0x9A15, read from the ROM)*.

### Rules

*(code, bank 0, fourth pass)*

- **B cycles a mark** on a covered square: covered → flag (mine counter − 1, sfx 0x14) → a second
  mark (counter + 1 again) → covered (`mine_cycle_mark` 0x08CE2B). What the second mark looks
  like was not checked in play (a question mark is *inferred*).
- **A** on a covered square opens it; an empty square floods open its region; a mine loses the
  game (`mine_open_cell` 0x08CA0D).
- **A + B (chord):** with B held, A on an opened number whose flagged neighbours equal the number
  opens all its other neighbours (`mine_chord` 0x08CBAA, `mine_open_neighbours` 0x08C694); the 3 × 3
  highlight seen in play is this control.
- **Pressed look** *(sixth pass)*: while A is held alone on a covered square, the square is drawn
  pressed (`mine_press_cell` 0x08CA81); while A and B are both held, the square and its eight
  neighbours are drawn pressed (`mine_press_neighbours` 0x08CAAA). Moving the cursor with a key
  held redraws the old squares released (`mine_release_on_move` 0x08CD7A). This is the 3 × 3
  highlight seen in play.
- **Lost game:** sfx 0xC1; every flag on a square without a mine is drawn as a wrong flag, and
  every mine is shown (`mine_show_mines` 0x08C8CC), as observed.
- **Won game:** every mine is drawn flagged (`mine_flag_all_mines` 0x08C3C7) and the time is kept
  as the **best time of that difficulty** when there is none yet or it is better
  (`mine_save_best_time` 0x08C487; [0x17BC]–[0x17BE], shown by RECORDS,
  `mine_menu_draw_best_times` 0x05FB5B).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the square cursor; menu selection *(observed)* |
| A | uncover; confirm in menus *(observed)* |
| B | flag → second mark → covered again *(observed for the flag; the cycle from code)*; in menus, back (title → leave the game) *(code)* |
| A + B | chord: open the neighbours of a number whose flags are all placed *(code; the 3 × 3 highlight observed)* |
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
  0x9A15/0x9A16 (9/9, 16/16, 17/25), mines at 0x9A1B (10, 40, 99) (`mine_new_board` 0x0A302C); see
  Gameplay.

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
| `mine_cell_buttons` / `mine_open_cell` / `mine_cycle_mark` / `mine_chord` | 0x08CEB0 / 0x08CA0D / 0x08CE2B / 0x08CBAA | A open, B mark cycle, A+B chord |
| `mine_place_mines` / `mine_count_neighbours` | 0x08F1FC / 0x08F2FD | new board: mines at random, numbers |
| `mine_show_mines` / `mine_flag_all_mines` | 0x08C8CC / 0x08C3C7 | lost (wrong flags shown) / won |
| `mine_save_best_time` / `mine_init_hud` | 0x08C487 / 0x0A2F10 | best time per difficulty / counter 10, 40, 99 |
| [0x17BC] / [0x17BD] / [0x17BE] | RAM | best times EASY / NORMAL / HARD |
| [0x1601] | RAM | game state |
| [0x17B9] / [0x17BA] / [0x17BB] | RAM | menu screen / title cursor / difficulty 0–2 |
| [0x17AB] / [0x17AC] / [0x17AD] | RAM | mines left / squares / safe squares left |
| [0x17AF]/[0x17B0] | RAM | cursor x/y |
| [0x17B7] | RAM | clock (three 5-bit digits) |
| `mine_update_cell` / `mine_get_cell_code` / `mine_cell_tile` | 0x08F741 / 0x08F634 / 0x08F462 | open or redraw one square (pressed or released look) |
| `mine_press_cell` / `mine_press_neighbours` | 0x08CA81 / 0x08CAAA | A held: pressed square; A + B held: pressed 3 × 3 block |
| `mine_release_neighbours` / `mine_release_on_move` / `mine_release_neighbours_at` | 0x08C7CC / 0x08CD7A / 0x08CBEE | the block back to normal |
| `mine_flood_open` / `mine_flood_open_cell` | 0x09B875 / 0x09B620 | empty square floods open its region (work list 0x189A) |
| `mine_copy_cell_tiles` / `mine_draw_board_frame` | 0x08EFB7 / 0x08EE35 | 3 × 3 tiles per square; the board's surround |

## Open questions

- Whether the best times are kept after power-off (they sit in RAM [0x17BC]–[0x17BE]; no save
  was seen in these routines); whether the first uncovered square can be a mine (the mines are
  placed when the board is made, `mine_place_mines` 0x08F1FC, which suggests it can *(inferred)*).
- (Answered: field sizes and mine counts, see Gameplay; RECORDS shows the best time of each
  difficulty.)
