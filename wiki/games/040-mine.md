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
| B | place a flag *(observed; removing a flag not tried)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

NEW GAME / RECORDS → DIFFICULTY → play → GAME OVER *(observed)*. RECORDS, EASY, HARD, a
won game and what follows GAME OVER were not visited.

## Graphics

*(observed)* A misty forest photo-like background with a wooden top bar (bomb, smiley, clock
plates); the field is drawn in leafy green tiles, opened squares in sand colour, mines as small
black bombs.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 84–99 sample starts per 300 frames, 16
distinct waves; none while the pause box was up. The game-over moment was not traced.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame *(code: wait argument 2)*, but the clock still shows real seconds
  *(observed)*, so it must count 30 game ticks per second or read another clock (not checked).

## Open questions

- Field size and mine count for EASY and HARD; what RECORDS stores (in RAM only, or kept?);
  whether the first uncovered square can be a mine.
