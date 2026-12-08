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

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Bright children's-book style: glossy fruit on white cards with cyan borders, a
pinwheel-like card back with a purple question mark, a flower-and-leaf frame; a dissolving
"swirl" effect when cards turn.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 42–48 sample starts per 300 frames, 10
distinct waves (waves at 0x0FE02F–0x10254F, a different area from the PUZZLE games of banks
0–5); none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. The only PUZZLE entry in bank 7.

### Code map

*(code, bank 7)* This game uses the quiz shell shared by the twenty question games of bank 7
(feedback banner and Achievement block identical in all; see [Find The Largest
Number](450-find-the-largest-number.md#code-map)).

| Routine or RAM | Address | Role |
|---|---|---|
| `memorytest_main` | 0x023972 | per-frame handler |
| `memorytest_draw_screen` | 0x023A8F | draw_screen(n): blank palette, clears both TEXT maps and the sprites, TEXT1 = map 0 + … |
| `memorytest_input` | 0x023BB9 | arrow keys (key_read_vk 0x25-0x28) move the cursor (0x1604) with sfx 3, A selects (sfx … |
| `memorytest_play_unit` | 0x023C6A | stages 1-3: draw_screen(2) on the first frame (0x1600 == 0), then input and question each … |
| `memorytest_question` | 0x023C85 | one memory question: shows cards (meta-sprite 0x2E) with sfx 0x5C, hides them, picks with … |
| `memorytest_next_screen` | 0x023AF8 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `memorytest_feedback_update` | 0x039B8C | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `memorytest_achievement_screen` | 0x0399D6 | stars per unit from the result bits; A closes it |
| `memorytest_record_right_answer` | 0x039BFE | result word of the unit, one bit per right answer |
| `memorytest_finish_and_exit` | 0x039C54 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1603] | RAM | unit 0–2 |
| [0x1602] | RAM | question 0–7 |
| [0x1622] / [0x1623] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- Whether difficulty (number of cards) rises between units (the card to find is picked with
  rand(4) *(code, `memorytest_question` 0x023C85)*). A game is 3
  units of 8 rounds, and a wrong answer just moves on with the cross *(code)*.
