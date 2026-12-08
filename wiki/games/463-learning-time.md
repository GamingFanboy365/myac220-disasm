# Learning Time (LEARNING TIME)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 463 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 14 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 463` |

A clock-reading quiz: an analogue alarm clock shows a time and the player picks the matching
digital time from three cards *(observed)*. Despite the "Learning" name it is a quiz, not one of
the card viewers ([Learning Fruits](481-learning-fruits.md) and others). Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Matching](464-matching.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 463 of the bank's main switch, at 0x034C25, calls
**`learningtime_main` (0x026EEA)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C2E): the game logic runs every second frame. The twin case 563
at 0x034C33 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A blue alarm clock in a frosted panel at the top, and three white cards with times below
  ("12:00", "9:00", "6:00" for the first clock). A red dashed frame marks the chosen card.
- A right answer clears the other two cards and leaves the chosen one in the middle, then the tick;
  a wrong answer shows the cross.
- Clocks seen: 12:00 (right), 1:00 (answered 6:00, wrong), 3:00 (right), then a yellow alarm clock
  with cards 7:00, 4:00 and 5:00. All whole hours.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Down | move the frame *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* An orange evening sky with clouds and a small house behind a hill; cards with a thin
coloured border and large black digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 19–31 sample starts per 250 idle frames (the same counts as
[Find The Picture](456-find-the-picture.md), so probably the same tune *(inferred)*), no drop-out;
move 0x0480B7, choose 0x04820B, pause 0x047565.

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
| `learningtime_main` | 0x026EEA | per-frame handler |
| `learningtime_draw_screen` | 0x026FCC | draw_screen(n): blank palette, clears both maps and the sprites; n == 1: TEXT1 = map 1 … |
| `learningtime_play_unit` | 0x027068 | stages 1-3: draw_screen(2) on the first frame, then input and question |
| `learningtime_question` | 0x027083 | one clock question: draws the clock (0x55) and hands (0x52) and the answer choices; right … |
| `learningtime_input` | 0x027476 | Up/Left and Down/Right move the cursor 0x160D (sfx 3), A answers (sfx 4); key 0x0D (port … |
| `learningtime_next_screen` | 0x027504 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `learningtime_feedback_update` | 0x03A526 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `learningtime_achievement_screen` | 0x03A372 | stars per unit from the result bits; A closes it |
| `learningtime_record_right_answer` | 0x03A598 | result word of the unit, one bit per right answer |
| `learningtime_finish_and_exit` | 0x03A5EE | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160F] / [0x1610] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- Do later units use half hours or minutes?
