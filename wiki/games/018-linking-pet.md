# Linking Pet (LINKING PET)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 18 |
| Program ID | 0x02 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → RELAX, entry 2 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 18` |

A pair-matching board of dog pictures: two identical tiles are picked to remove them. Games of
the Shisen-Sho family work this way, with the extra rule that the two tiles must be joined by a
clear path with at most two bends (checked with a web search:
[Wikipedia, "Shisen-Sho"](https://en.wikipedia.org/wiki/Shisen-Sho)); whether Linking Pet uses
that path rule was not checked. Program 0x02 also runs [Tennis](010-tennis.md),
[Golf](012-golf.md), [Benthal Jewel](017-benthal-jewel.md), Shudu, Move Box and 100 Floor.

Code entry points *(code, bank 0)*: the menu's screen dispatcher sends screen 18 to 0x0A1717,
which calls **`linkingpet_main` (0x0A7265)**, then the battery icon routine, then the frame wait
0x0A6E50 with argument 2 (call at 0x0A1726).

## Gameplay

*(observed)*

- "START" over a board of 10 × 6 square tiles, each a photograph-style dog face (many breeds,
  several copies of each).
- HUD: **LEVEL 1** at top left, a magnifying glass with **× 2** at top centre, a five-digit score
  at top right, and a red/yellow bar along the bottom that shrinks (a timer *(inferred)*).
- A green square cursor with a heart-tipped wand moves over the board. In the scripted run pairs
  were removed (two gaps opened in the top row) and the score went 0 → 50 → 100, i.e. 50 points
  per pair *(inferred from two steps)*.
- The magnifier count fell from 2 to 1 to 0 during the run; it is probably a hint that shows a
  matching pair *(inferred)*.
- The timer bar was refilled at times rather than only shrinking (seen between frames 1 375 and
  2 500); whether a removed pair adds time was not determined. The end of the timer was not reached
  in 3 000 frames.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | pick a tile *(observed: pairs were removed after A presses)* |
| B | probably use a magnifier hint *(inferred: the count fell while B and A were being pressed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START → play *(observed)*. Level clear, time-out and level 2 were not reached.

## Graphics

*(observed)* A metal-grey frame printed with paw marks around the board; the tiles are detailed
dog portraits on coloured backgrounds; yellow italic "LEVEL" lettering and round yellow score
digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 120–130 sample starts per 500 frames during play, 17–20
distinct waves. With the emulator build that fixes the song-loop timing, a 2 700-frame run with no
input started 46–81 samples per 300 frames from start to end, with no gap *(observed)*. Earlier
builds stopped all sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Runs inside the menu bank; frame wait argument 2 *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `linkingpet_main` | 0x0A7265 | per-frame handler (screen 18) |
| `linkingpet_init` | 0x09BECB | palettes 0x1A/6/0x21, game variables |

## Open questions

- The exact pairing rule (path with bends or any two equal tiles), time per level, and what the
  magnifier does.
