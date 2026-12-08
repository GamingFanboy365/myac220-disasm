# Number Sequence (NUMBER SEQUENCE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 452 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 5 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 452` |

A fill-the-gap number quiz: a picket fence numbered 1 to 9 has two numbers missing, a cloud shows
one number, and the player puts it into the right gap *(observed)*. Question flow, feedback and
the "Achievement" screen are those of [Find The Largest Number](450-find-the-largest-number.md).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Missing Letters](455-missing-letters.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 452 of the bank's main switch, at 0x034B5F, calls
**`numbersequence_main` (0x02563D)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034B68): the game logic runs every second frame. The twin case 552
at 0x034B6D runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; runs as in [Find The Largest Number](450-find-the-largest-number.md#gameplay): idle,
scripted presses, and A every 120 frames for 4 000 frames)*

- Title card "Number Sequence" (numbers on a wooden board), then a meadow with a windmill. Along the
  bottom a fence of nine pastel pickets carries the numbers 1–9 with two pickets blank; a pink
  cloud near the top shows the number to place. The cursor is a highlighted blank picket.
- A drops the cloud number into the selected gap: a tick if it belongs there, a cross if not; one
  try per question. First questions: 6 (gaps at 3 and 6), 2 (gaps at 2 and 7), 7, 8, 7, 3.
- Unit 1 has eight questions with the fence counting up 1–9; after the "Achievement" screen
  ("Unit1", eight stars) unit 2 uses a fence counting **down** 9–1 *(observed in the 4 000-frame
  run)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose the gap *(observed)* |
| A | place the number *(observed)* |
| Back | "paused" box *(observed)* |
| Up / Down / B | no effect seen / not tried |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 (descending fence) *(observed)*.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Blue sky, rolling green hills, a red-roofed windmill, a pink-edged cloud with the
number; the fence pickets are pastel with large coloured digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 17–25 sample starts per 250 frames over 2 000 idle frames, no
drop-out; channel-0 effects as in Find The Largest Number (0x0480B7 move, 0x047565 pause).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 7)* This game uses the quiz shell shared by the twenty question games of bank 7
(feedback banner and Achievement block identical in all; see [Find The Largest
Number](450-find-the-largest-number.md#code-map)).

| Routine or RAM | Address | Role |
|---|---|---|
| `numbersequence_main` | 0x02563D | per-frame handler |
| `numbersequence_draw_background` | 0x025786 | blank palette, clears both maps and the sprites, TEXT1 = map 0, palette set 6; copies the … |
| `numbersequence_unit1` | 0x025849 | stage 1: draw_background and question(0x1612, 0x8A30) on the first frame, then … |
| `numbersequence_unit2` | 0x025875 | stage 2: as unit1 with the table 0x8AC0 |
| `numbersequence_unit3` | 0x0258A1 | stage 3: as unit1 with the table 0x8B50 |
| `numbersequence_next_screen` | 0x03D954 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `numbersequence_feedback_update` | 0x03BB7A | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `numbersequence_achievement_screen` | 0x03B9CA | stars per unit from the result bits; A closes it |
| `numbersequence_record_right_answer` | 0x03BBEC | result word of the unit, one bit per right answer |
| `numbersequence_finish_and_exit` | 0x03BC42 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1605] | RAM | unit 0–2 |
| [0x1604] | RAM | question 0–7 |
| [0x161B] / [0x161C] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 3 units of 8 questions; see Screens and modes.)
