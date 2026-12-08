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

## Open questions

- The move input (perhaps the glove has to be on a piece that can legally move); capture and
  king rules; whether the win/lose counters persist.
