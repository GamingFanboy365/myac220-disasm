# Cups Changing (CUPS CHANGING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 58 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 4 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 58` |

A shell game: a chip is hidden under one of three metal cups, the cups are shuffled, and the
player points at the cup that should hold the chip, as in the traditional shell game (checked
with a web search: [Wikipedia, "Shell game"](https://en.wikipedia.org/wiki/Shell_game)). Program 0x12 also runs
[Polar Slot Machine](081-polar-slot-machine.md), [30 Degree](057-30-degree.md),
[PaoPao](059-paopao.md), the hidden [Diamond Forest](060-diamond-forest.md) and several other
Mini Games (Big Shot Checker, Sea Fight, Pocket Change, Brain Challenge, Robot War, West Cowboy,
Happy Night, Bumper Balls, Highway Racing, Track Racing, Mini Soccer).

Code entry points *(code, bank 1)*: case 58 of the program's main switch, at 0x0C3B06, calls
**`cupschanging_main` (0x08FA1E)**, then the frame wait with argument 1 (call at 0x0C3B0F).

## Gameplay

*(observed)*

- The title plate "CUPS CHANGING" is at the top, three hearts at top left and "LEVEL 1" at top
  right.
- Three bell-shaped cups stand on a green casino table. At the start they are tipped up, a red
  chip slides under one, and the cups come down. They then swap places for a few moves (two
  cups pass each other in front of and behind the third).
- A white glove pointer then appears and can be moved freely. A over a cup lifts it.
- A wrong pick costs half a heart (from 6) and leaves that cup lifted; the round goes on and the
  player picks again until the chip is found *(observed; code 0x08E994, bank 1)*. An earlier
  report of a "stall" here was this wait: the test script simply sent no more input.
- A only lifts a cup whose state is 0 and only when the pointer is within about ±21 px of the
  cup's centre horizontally (hit box cupX−22 < x < cupX+22, cupY−33 < y < cupY+10)
  *(code 0x08E829; cups are objects at 0x17F0 + i·0x29, pointer at 0x165A/0x165C)*. A over a
  cup that is already lifted, or beside a cup, does nothing.
- Finding the chip shows LEVEL COMPLETED, then LEVEL 2, where the three cups stand in a triangle;
  hearts carry over *(observed)*. The correct cup is object [0x161E] *(code 0x08E978)*.
- Losing the last half heart sets state 0x1600 = 2, 0x1601 = 4 (game over) *(code 0x08E9A8; not
  seen)*.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the glove pointer anywhere on the table *(observed)* |
| A | lift the cup under the pointer *(observed; one press with the pointer just left of the left cup did nothing)* |
| B | ignored while picking *(code 0x08F99C)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → hide → shuffle → pick (repeat until found) → LEVEL COMPLETED → LEVEL 2 *(observed)*.
The game-over screen was not reached. In code there are **8 levels**: each sets its own round
variables from the level number (`cupschanging_round_reset` 0x08F76F), and after the eighth an
all-clear banner shows and the game returns to the menu (`cupschanging_round_cleared` 0x08F95B)
*(code, bank 1)*.

*(code, bank 1, tenth pass)* **Shuffling.** One pair of cups swaps at a time, or two pairs at
once when there are more than 3 cups and rand(100) ≥ 30 − 2 × round, so double swaps get more
likely in later rounds. Each pair is a random idle cup, the chip's cup when rand(100) > 50, and
another idle cup, so the chip's cup takes part in over half the swaps
(`cupschanging_start_swaps` 0x08E6C0). The delay between swaps by round comes from table 0xB37D (`cupschanging_cups_move` 0x08ED72):
10, 8, 6, 6, 5, 4, 4, 3, 3, so the shuffling speeds up. The glove is kept within x 10–300 and
y 10–220 (`cupschanging_pointer_move` 0x08EB60).

## Graphics

*(observed)* A casino table seen from above at an angle: green felt with gold ring marks where the
cups stand, a card deck and a cigar at top left, a wooden rim with four small chip icons along the
bottom edge (one marked ×2; their use was not determined).

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 200–270 sample starts per 500 frames while the game was
being played. With the emulator build that fixes the song-loop timing, a 2 700-frame run with no
input started 122–158 samples per 300 frames from start to end, with no gap, so the game keeps
playing sound while it waits for a pick *(observed)*. Earlier builds fell silent after about frame
500 in that run (an emulator bug, since fixed).

## Unused content

None found. The meaning of the chip icons on the rim was not determined.

## Notes for ports

- Frame wait argument 1 *(code)*.
- The pointer is free-moving, not a three-position cursor *(observed)*.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `cupschanging_main` / `cupschanging_init` | 0x08FA1E / 0x08DD77 | per-frame handler / set-up on entry |
| `cupschanging_round_reset` / `cupschanging_round_show` | 0x08F76F / 0x08F8BE | state 0: round variables by round number, scene |
| `cupschanging_read_input` | 0x08F97B | state 1: pointer and pick (B ignored, 0x08F99C) |
| cup hit test / wrong pick | 0x08E829 / 0x08E994 | lift only cups under the pointer; half a heart lost |
| `cupschanging_round_cleared` | 0x08F95B | next level, or all clear after level 8 |
| `cupschanging_draw_hud` | 0x0BD5EA | LEVEL and hearts |
| `cupschanging_banner_update` | 0x0BD9B8 | banner states 0–7 (brickblaster template) |
| [0x1600] / [0x1601] | RAM | main state (0 set-up, 1 play, 2 banner) / banner state |
| [0x1610] | RAM | level, 0-based (8 levels) |
| [0x1612] | RAM | half hearts (6 at the start) |
| `cupschanging_start_swaps` / `cupschanging_pointer_move` | 0x08E6C0 / 0x08EB60 | one or two pairs swap; swap delay table 0xB37D / glove kept in x 10–300, y 10–220 |
| [0x161E] | RAM | the cup that holds the chip |
| 0x17F0 + i·0x29 / 0x165A, 0x165C | RAM | cup objects / pointer x, y |

## Open questions

- What do the ×2 and other chip icons do? (Answered: shuffling speeds up, with shorter swap
  delays and more double swaps in later rounds *(code)*; 8 levels.)
