# Memory Test (MEMORY TEST)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 467 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Mini Game → PUZZLE, entry 36 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 467` |

A picture-memory game: some fruit cards are shown, then turned face down, and the player must
point at the card in the row below that matches the hidden one *(observed)*. It is listed under
PUZZLE although its catalog number lies in the Education range (468–476 are Hide And Seek, Which
One Is Redundant, Find The Other Part, Find The Figure, Tangram, Divide Cookies Evenly, Find The
Most Heavy, Percussion and What Is The Most, all on program 0x73). It is a game, not the
system's hidden RAM test ([wiki/menu/test-mode.md](../menu/test-mode.md), whose screen is also
headed "MEMORY TEST").

Code entry points *(code, bank 7)*:

- `main` case 467 at 0x034C7D calls **`memorytest_main` (0x023972)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x034C86).
- The twin case 567 at 0x034C8B runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- Title card **Memory Test** (a cartoon pencil-sharpener-like character with a question mark, two
  picture cards) on a green checked lawn with daisies.
- Two cards at the top and four at the bottom, all showing a purple question mark. The two top
  cards turn over (pineapple, pear), then the bottom four are shown (banana, pear, pineapple,
  apple) and one top card turns back to the question mark.
- A red dashed frame moves along the bottom row with Left/Right. A on the matching card: the
  frame turns yellow, the hidden top card flips back, the screen darkens and a green tick
  appears. The next round deals new cards (banana and apple seen).
- No score, timer or lives display was seen; what happens on a wrong choice was not tested.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the frame along the bottom row *(observed)* |
| A | choose the framed card *(observed)* |
| Up / Down, B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Title → rounds of show / hide / choose, each ended by a tick *(observed: two rounds)*. The end of
the game was not reached.

## Graphics

*(observed)* Bright children's-book style: glossy fruit on white cards with cyan borders, a
pinwheel-like card back with a purple question mark, a flower-and-leaf frame; a dissolving
"swirl" effect when cards turn.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 42–48 sample starts per 300 frames, 10
distinct waves (waves at 0x0FE02F–0x10254F, a different area from the PUZZLE games of banks
0–5); none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*. The only PUZZLE entry in bank 7.

## Open questions

- How many rounds make a game; the effect of a wrong answer; whether difficulty (number of
  cards) rises.
