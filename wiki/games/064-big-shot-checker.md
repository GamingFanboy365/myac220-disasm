# Big Shot Checker (BIG SHOT CHECKER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 64 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → PUZZLE, entry 9 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 64` |

A checkers game against the computer on an 8 × 8 board, 12 pieces a side on the dark squares of
the three nearest rows. That set-up is the one of English draughts (checkers) (checked with a web
search: [Wikipedia, "English draughts"](https://en.wikipedia.org/wiki/English_draughts)); the
rules in play (forced captures, kings) were not reached. Program 0x12 also runs
[Sea Fight](067-sea-fight.md), [Pocket Change](080-pocket-change.md),
[Brain Challenge](082-brain-challenge.md), [Robot War](056-robot-war.md),
[West Cowboy](061-west-cowboy.md), [Cups Changing](058-cups-changing.md),
[Polar Slot Machine](081-polar-slot-machine.md), [Mini Soccer](083-mini-soccer.md) and other
Mini Games.

Code entry points *(code, bank 1)*:

- `main` case 64 at 0x0C3B5E calls **`bigshotchecker_main` (0x04C403)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` (0x0CB886) with argument 2 (call at 0x0C3B67).
- The twin case 164 at 0x0C3B6C reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- The board appears at once: pale-yellow and light-blue squares, 12 red pieces at the top (CPU)
  and 12 gold coin-like pieces at the bottom (HUMAN), on the blue squares.
- Panel at the right: **CPU win 000 / lose 000** and **HUMAN win 000 / lose 000**.
- A white glove moves one square per press (holding repeats). With the glove on a gold piece of
  the front row, A gave no visible selection, and the following D-pad and A presses moved no
  piece in three runs. The computer made no move either, so the human probably moves first and
  the move input was simply not found *(inferred)*.

### Rules

*(code, bank 1)*

- **Glove:** the D-pad moves it one square per press; held, it repeats after a delay of 0x1E game
  frames, then faster (0x19, 0x14, 0x0F) (`bigshotchecker_read_input` 0x04C65E). The square under
  it is column ([0x16AE] − 6) / 0x1F, row ([0x16AF] − 10) / 0x1B (`bigshotchecker_cursor_cell`
  0x04EBB7).
- When a piece is selected ([0x16B4]), markers are drawn on the squares it can move to
  (`bigshotchecker_draw_move_targets` 0x04F6E5, *inferred* from the routine's use of the piece's
  diagonal neighbours).
- **Winning and losing:** the side that cannot move loses. At the start of the CPU's turn, when
  the CPU has no move (`bigshotchecker_cpu_find_move` 0x04EF61 finds none for pieces 0–11), the
  human wins: state 3 plays sfx 4 and blinks a banner for 90 frames
  (`bigshotchecker_check_cpu_stuck` 0x04F55A, `bigshotchecker_win_banner` 0x04CB20). At the start
  of the human's turn, when none of the human's pieces 12–23 can move (each tested with
  `bigshotchecker_piece_can_move` 0x04EBE8, diagonal steps and jumps), the CPU wins: state 4, sfx
  5, a banner for 90 frames (`bigshotchecker_check_human_stuck` 0x04F587,
  `bigshotchecker_lose_banner` 0x04CBA8). That a side with no pieces left also has no move is
  *inferred*. *(Tenth pass.)* Earlier passes had the two routine names the other way round; the
  rules were right. *(observed)* With no input (the human to move), a break on 0x04F587 stops at
  frame 79 and a break on 0x04F55A never stops in 900 frames.
- **Counters:** two RAM counters, capped at 999: [0x16FC] = **CPU wins** = human losses and
  [0x16FD] = **human wins** = CPU losses (`bigshotchecker_check_human_stuck` 0x04F587 adds to
  [0x16FC], `bigshotchecker_check_cpu_stuck` 0x04F55A to [0x16FD]) *(code, tenth pass; earlier
  passes had them swapped)*. *(observed)* With `bigshotchecker_piece_can_move` patched to return 0
  (`MYAC_PATCH="1:0x04EBE8=0x9240,0x9A90"`), so that the human cannot move, [0x16FC] went from 0
  to 1 at frame 78 (written at 0x04F5C0) and [0x16FD] stayed 0. Each counter is drawn in two
  places of the panel (`bigshotchecker_draw_counters` 0x04FA91), so "CPU win" always equals "HUMAN
  lose". They live in
  RAM only; nothing is saved.
- **The computer always captures when it can** *(code, tenth pass)*: `bigshotchecker_cpu_find_move`
  (0x04EF61) tries its pieces with four searches in order: a capture, a step that guards a
  threatened piece, a safe step, then any step (table 0xB5BA). Whether the human is forced to
  capture was not read.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove *(observed)* |
| A | select / place a piece *(inferred; no move was made in the runs)* |
| B | no effect seen *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play only *(observed)*. No move, game end or result screen was reached.

## Graphics

*(observed)* The board lies on a desk drawn from above: paper clips, a pencil, a red marker, star
stickers, a sheet of paper under the panel. Pieces are shaded discs with a relief pattern; the
win/lose counters use yellow and orange pixel digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 59–79 sample starts per 300 frames, 15
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `bigshotchecker_main` / `bigshotchecker_init` | 0x04C403 / 0x04C455 | per-frame handler (table 0xB599) / set-up on entry |
| `bigshotchecker_setup` | 0x04C4C4 | state 0: board, pieces, panels |
| `bigshotchecker_start_banner` | 0x04CAD5 | state 1: start banner |
| `bigshotchecker_play` | 0x04C5AD | state 2: one frame of play |
| `bigshotchecker_draw_cursor` | 0x04EB9C | glove at ([0x16AE], [0x16AF]) |
| [0x1601] | RAM | screen state |
| `bigshotchecker_read_input` | 0x04C65E | glove moves with repeat |
| `bigshotchecker_cursor_cell` | 0x04EBB7 | board cell under the glove |
| `bigshotchecker_piece_can_move` | 0x04EBE8 | diagonal steps and jumps of a piece |
| `bigshotchecker_check_cpu_stuck` / `_check_human_stuck` | 0x04F55A / 0x04F587 | the side that cannot move loses (names swapped in the tenth pass) |
| `bigshotchecker_cpu_find_move` | 0x04EF61 | CPU move: a capture if it can, else a guarding step, a safe step, any step (table 0xB5BA) |
| `bigshotchecker_win_banner` / `_lose_banner` | 0x04CB20 / 0x04CBA8 | states 3 and 4 |
| `bigshotchecker_draw_counters` | 0x04FA91 | the four panel numbers from two counters |
| [0x16AE] / [0x16AF] | RAM | glove x / y |
| [0x16B2] | RAM | board word under the glove |
| [0x16FC] / [0x16FD] | RAM | CPU wins / human wins (max 999) |

## Open questions

- The move input (perhaps the glove has to be on a piece that can legally move); capture and
  king rules. (Answered: the counters are RAM only, and the side that cannot move loses *(code)*.)
- A short test with 3-frame presses (Down, A, Up, Left, A from frame 200) did not move the glove at
  all *(observed)*, so the presses may need to be longer; not followed further.
