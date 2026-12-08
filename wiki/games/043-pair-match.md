# Pair Match (PAIR MATCH)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 43 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 5 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 43` |

Despite its name, a swap-and-match board game: neighbouring pieces are swapped to line up three of
a kind, which then disappear. This is the mechanic of PopCap's Bejeweled (checked with a web
search: [Wikipedia, "Bejeweled (video game)"](https://en.wikipedia.org/wiki/Bejeweled_(video_game)));
no link between the two was checked. Program 0x11 also runs [Gather Eggs](052-gather-eggs.md),
[Brick Blaster](050-brick-blaster.md), [Forest Adventure](251-forest-adventure.md),
[Paper Planes](261-paper-planes.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 43 of the program's main switch, at 0x0C3A82, calls
**`pairmatch_main` (0x0C973C)**, then the frame wait with argument 2 (call at 0x0C3A8B).

## Gameplay

*(observed)*

- "LEVEL 01" over an empty 8 × 8 grid, then the board fills with pieces: silver coins, gold
  coins, grey rocks, clay pots, pickaxes/hammers, stacked logs and orange leaves (seven kinds).
- A block of squares in the middle of the board has a lighter grey background; these squares
  stayed light after matches over them in play. In code they are the **level goal**: each level
  loads a table of squares to clear (`pairmatch_load_level_layout` 0x0661F7), matches over a
  square count it down (`pairmatch_score_matches` 0x066C56), and the level is done when every
  entry is cleared (`pairmatch_level_done` 0x0685C6) *(code, bank 1)*.
- HUD on the left: **LEVEL 01**, **LIVES 03**, **SCORE 00000**, and a magnifier labelled **HINT**
  with a count (× 3). A **TIME** bar runs along the bottom of the board.
- A red dashed square cursor moves over the board. Matches scored **30** each in the scripted
  run (0 → 30 → 60 → 90); matched pieces vanish in a sparkle and the pieces above fall in.
- The HINT count fell 3 → 2 → 1 → 0 during the run.
- LIVES stayed 03 and the TIME bar did not run out in 3 000 frames.
- *(code, bank 1)* The board is 9 columns × 8 rows in RAM (cursor column 0–8, row 0–7); the "8 × 8"
  count above was not rechecked. Running out of time costs a life, refills the timer and resets the
  hints to 3 (`pairmatch_time_up` 0x068125); no lives left ends the game. Matches add time; a life
  is awarded every 8 000 points and a hint every 4 000. When no move is left, a banner shows and the
  board is refilled. After a level, the time left is counted into the score (10 points per step).
  There are **10 levels**; after the tenth a final banner shows and the game leaves to the menu.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | select a piece; with it selected, a D-pad press picks the neighbour to swap with *(code, `pairmatch_select_input` 0x066729)* |
| B | use a hint: shows a possible swap *(code, `pairmatch_handle_input` 0x0663B4; the count fell while B was pressed, observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → play *(observed)*. Level clear, time-out and loss of a life were not reached.

## Graphics

*(observed)* A wooden frame around a dark green 8 × 8 grid, with a forest scene behind; the HUD
labels sit on wooden signs at the left.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 7–11 distinct waves: a short music loop *(inferred)*. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 19–32
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `pairmatch_main` / `pairmatch_init` | 0x0C973C / 0x0C9556 | per-frame handler / set-up on entry |
| `pairmatch_level_reset` / `pairmatch_setup_board` | 0x065FBF / 0x06638D | state 0: timer, board, square table |
| `pairmatch_load_level_layout` | 0x0661F7 | level's 9 × 8 table of squares to clear (flash 0x1FEC30) |
| `pairmatch_level_intro` | 0x06824E | state 1: LEVEL banner |
| `pairmatch_handle_input` / `pairmatch_update_board` | 0x0663B4 / 0x067205 | state 2: cursor, hint, swap, clear, refill |
| `pairmatch_score_matches` | 0x066C56 | points, time bonus, extra life / hint awards |
| `pairmatch_update_timer` | 0x06861F | time bar; empty → state 4 |
| `pairmatch_no_moves_banner` / `pairmatch_time_up` | 0x068093 / 0x068125 | states 3 and 4 |
| `pairmatch_result_banner` / `pairmatch_time_bonus` | 0x067F02 / 0x0686EB | states 5 and 6 |
| `pairmatch_all_clear_exit` | 0x067FD9 | state 7: after level 10 |
| [0x1607] | RAM | low byte state 0–7, high byte level (0–9) |
| [0x1608] | RAM | low byte lives, high byte hints |
| [0x1601]:[0x1602] | RAM | score (max 99 999) |
| [0x1611]:[0x1612] | RAM | timer (full = 0x740) |
| 0x1621 / 0x1669 | RAM | board / squares still to clear, 9 × 8 words each |

## Open questions

- None left from play: the level goal (clear the light squares) and the cost of a life (time
  running out) are settled above *(code)*. The level time rates (table 0x9984) were not read.
