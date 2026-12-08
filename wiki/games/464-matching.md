# Matching (MATCHING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 464 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 15 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 464` |

A shape-halves quiz: the left half of a shape is shown and the player picks its right half from
four pieces *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md); compare
[Find The Other Part](470-find-the-other-part.md), which uses top and bottom halves.

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 464 of the bank's main switch, at 0x034C3B, calls
**`matching_main` (0x035298)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C44): the game logic runs every second frame. The twin case 564
at 0x034C49 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A cloud-shaped glass panel split by a dashed vertical line, with the left half of a shape in it
  (a red triangle, a green hexagon, a purple circle, a blue shape ...). Four candidate halves sit in
  a bar at the bottom; a red dashed frame marks the chosen one.
- A wrong piece puts a big red X in the empty half, then the cross. The right piece slides into
  place, the shape joins up with a sparkle of stars, then the tick.
- Two of four answers in the scripted run were right (hexagon, circle).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the frame *(observed)* |
| Down | moved the frame from the first to the fourth piece *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Sky and clouds over a green hill; glossy coloured geometric pieces.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 33–45 sample starts per 250 idle frames, no drop-out. After a
right answer channel 1 starts 0x081489 (about 55 frames after A) and 0x0969CB (about 145 frames
after); choose 0x04820B, pause 0x047565.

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
| `matching_main` | 0x035298 | per-frame handler |
| `matching_play_unit` | 0x0353DB | stages 1-3: draw_background on the first frame, input, question |
| `matching_question` | 0x0353F7 | question state machine (switch on 0x1607): matching_draw_items, fade in, step routines; … |
| `matching_draw_background` | 0x03C39B | clears sprites and maps, TEXT1 = map 0, palette set 6 |
| `matching_draw_items` | 0x03C3DE | draws the question picture (x 0x55, y 0x4F) and four answer pictures along y 0xBB |
| `matching_next_screen` | 0x03C2DA | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `matching_feedback_update` | 0x038EB5 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `matching_achievement_screen` | 0x038CFF | stars per unit from the result bits; A closes it |
| `matching_record_right_answer` | 0x038F27 | result word of the unit, one bit per right answer |
| `matching_finish_and_exit` | 0x038F7D | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160E] / [0x160F] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 8 questions per unit, 3 units; see Screens and modes.)
