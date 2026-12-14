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
- The magnifier count fell from 2 to 1 to 0 during the run; it is a hint that shows a matching
  pair *(code, see Rules)*.
- The timer bar was refilled at times rather than only shrinking (seen between frames 1 375 and
  2 500). The end of the timer was not reached in 3 000 frames.

### Rules

*(code, bank 0, ninth pass)*

- **Pairing.** On the second pick, a tile of another kind is refused (sfx 0x46, and the second
  pick becomes the first). Two tiles of the same kind side by side match at once. If either tile
  is closed in on all four sides the pick is refused. Otherwise a path search tries the four
  directions, ordered by where the second tile lies; if all four fail the pick is refused with sfx
  0x46 (`linkingpet_check_pair` 0x069476, `linkingpet_path_search` 0x06936C). Whether the search
  limits the number of bends, as in Shisen-Sho, was not read.
- **Scoring.** +50 per pair removed, and +500 more when the board is emptied; the score is capped
  at 99 950 (`linkingpet_award_pair` 0x069A7A). This matches the observed 0 → 50 → 100.
- **Time.** Each removed pair sets the timer bar back 4 steps (0x069A7A), which explains the
  observed refills. The bar moves one step every [0x1651] frames: 0x17 on level 1, then 0x15,
  0x14, 0x13 … down to 0x0D by level 16, so time runs out faster on later levels
  (`linkingpet_next_level` 0x09C4E2). At the end of the bar the time-out sound 0x47 plays
  (`linkingpet_update` 0x069E19).
- **Magnifiers.** Every 8 000 points add a magnifier, up to 9, with sfx 0x0B (0x069A7A). B (key 7)
  uses one when any are left: sfx 0x0C, and the game finds a connectable pair and shows it
  (`linkingpet_use_hint` 0x069983, `linkingpet_input` 0x069B3B).
- **No pair left.** When no pair on the board connects, the remaining tiles' kinds are rewritten
  without rand, in list order: tile 0 keeps its kind and the next tile gets the kind of tile 0's
  partner, so those two are a pair; then the board is searched again
  (`linkingpet_rearrange_board` 0x09C572, `linkingpet_find_any_pair` 0x06986D).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the cursor *(observed)* |
| A | pick a tile (sfx 0x45) *(observed: pairs were removed after A presses; code, 0x069B3B)* |
| B | use a magnifier: shows a connectable pair *(code, `linkingpet_use_hint` 0x069983; the count fell while B and A were being pressed, observed)* |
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
| `linkingpet_input` | 0x069B3B | D-pad cursor, A pick (key 6), B magnifier (key 7) |
| `linkingpet_check_pair` / `linkingpet_path_search` | 0x069476 / 0x06936C | pair check; path search in four directions |
| `linkingpet_award_pair` | 0x069A7A | +50 (+500 for an empty board), timer back 4 steps, a magnifier every 8 000 |
| `linkingpet_use_hint` / `linkingpet_find_any_pair` | 0x069983 / 0x06986D | magnifier hint / search for any connectable pair |
| `linkingpet_rearrange_board` | 0x09C572 | no pair left: kinds rewritten so a pair exists |
| `linkingpet_next_level` | 0x09C4E2 | next level; timer step 0x17 down to 0x0D |
| `linkingpet_update` | 0x069E19 | every frame: sprites, timer bar, pair removal |
| [0x1644] / [0x1645] / [0x164A] / [0x164F] / [0x1651] | RAM | level / score / magnifiers / timer bar / frames per timer step |

## Open questions

- Whether the path search limits the number of bends. (Answered: a path is searched, side-by-side
  tiles match at once; the timer step per level; the magnifier shows a pair *(code)*.)
