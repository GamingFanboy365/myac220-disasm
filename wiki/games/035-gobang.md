# Gobang (GOBANG)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 35 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → PUZZLE, entry 4 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 35` |

A stone-placing board game against the computer on a 14 × 14 grid. "Gobang" is another name for
Gomoku, in which players take turns placing stones and the first to make an unbroken line of
five wins (checked with a web search:
[Wikipedia, "Gomoku"](https://en.wikipedia.org/wiki/Gomoku)); a five-in-a-row win was not
reached in the emulator. Program 0x03 also runs [Color Stone](026-color-stone.md),
[Baseball](011-baseball.md), [Table Tennis](022-table-tennis.md), [Bowling](021-bowling.md),
[Darts](027-darts.md), [Basketball](028-basketball.md), [Super Memory](016-super-memory.md),
Sub Warfare and Up Stairs.

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 35 to 0x0A186C,
which calls **`gobang_main` (0x056933)**, then the battery icon routine, sets 0x1FEE, and calls
the frame wait 0x0A6E50 with argument 1 (call at 0x0A1875).

## Gameplay

*(observed)*

- No title or options screen: the board appears at once. Columns are numbered 1–14 along the
  top, rows lettered A–N down the side; the lines are drawn over a faint map-like picture.
- HUD at the right: **PLAYER Win 000 / Lose 000**, **COMPUTER Win 000 / Lose 000**, **TURN**
  with a black stone, and a round **TIME** clock counting up (00:34 about 2 050 frames in: real
  time).
- The player places black. A dashed square is the cursor. After A places a black stone, the
  computer answers at once with a white stone next to it.
- Pressing B removed the last black/white pair (twice seen: back to the earlier position).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor one point *(observed)* |
| A | place a black stone *(observed)* |
| B | take back the last move pair *(observed twice)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play only *(observed)*. A won or lost game, and any result screen, were not reached in
2 400 frames.

## Graphics

*(observed)* A pale-green paper board with a brown-and-teal watercolour shape behind the grid,
shiny black and white stones, gold diamond studs in the frame corners, a silver dial for the
clock.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 22–26 sample starts per 300 frames, 12
distinct waves: a quiet steady tune; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 1-frame wait in the menu bank *(code)*.
- The computer replies within the frame window of the press (no visible thinking delay)
  *(observed)*.

## Open questions

- Which line rule is used (exactly five, or five or more)? Does the computer ever move first?
  What does the clock measure (whole game or per turn)?
