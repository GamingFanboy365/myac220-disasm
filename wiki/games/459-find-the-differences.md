# Find The Differences (FIND THE DIFFERENCES)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 459 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 10 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 459` |

An odd-one-out quiz: four pictures in a 2 × 2 grid, one of which does not belong with the other
three *(observed)*. Despite the name there is no spot-the-difference picture pair. Flow and
feedback as in [Find The Largest Number](450-find-the-largest-number.md).

Program 0x72 also runs [Colors](458-colors.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Matching](464-matching.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 459 of the bank's main switch, at 0x034BF9, calls
**`findthedifferences_main` (0x031FE9)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C02): the game logic runs every second frame. The twin case 559
at 0x034C07 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- Four rounded glass panels over a beach scene; a pink pencil marks the chosen panel, starting top
  left.
- Questions seen: a watermelon among three balloons; three monkeys and a boy; a cap, a cowboy hat,
  a backpack and a character in a hat.
- A right answer (watermelon; backpack) gave the tick, then a big card of the chosen picture on a
  pink balloon-party screen for about 250 frames; a wrong one (a monkey) gave the cross.
- Presses during the big card and during the fade were ignored *(observed: Right at frames 460,
  690 and 720 had no effect)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Up / Down | move between the four panels *(observed for Down; the others inferred)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions → (right: big card) → next question *(observed)*. The "Achievement" screen
was not reached (three questions in 1 500 frames).

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). Right answers
set a bit in the unit's result word *(code)*.

## Graphics

*(observed)* A sea and sandy beach with a red post box at the right; frosted glass panels; the
big-card screen has pastel balloons.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 19–31 sample starts per 250 idle frames, no drop-out. After
a right answer a sample 0x081489 starts on channel 0 about 230 frames after A (seen twice); its
meaning was not determined.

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
| `findthedifferences_main` | 0x031FE9 | per-frame handler |
| `findthedifferences_draw_background` | 0x032135 | blank palette, clears TEXT1 and the sprites, palette set 6, TEXT1 = map 0 and map 1, … |
| `findthedifferences_unit1` | 0x032199 | stage 1: draw_background and question(0x907C, 0x9094) on the first frame, then input and … |
| `findthedifferences_unit2` | 0x0321CA | stage 2: as unit1 with the tables 0x9084/0x909C |
| `findthedifferences_unit3` | 0x0321FB | stage 3: as unit1 with the tables 0x908C/0x90A4 |
| `findthedifferences_next_screen` | 0x03D64E | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findthedifferences_feedback_update` | 0x0391EB | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findthedifferences_achievement_screen` | 0x039035 | stars per unit from the result bits; A closes it |
| `findthedifferences_record_right_answer` | 0x03925D | result word of the unit, one bit per right answer |
| `findthedifferences_finish_and_exit` | 0x0392B3 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1603] | RAM | question 0–7 |
| [0x160F] / [0x1610] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 8 questions per unit, 3 units; see Screens and modes.)
- Is the fourth picture in the hat question meant to be wearing a hat (making the backpack the odd
  one)? The small sprite was hard to read *(observed)*.
