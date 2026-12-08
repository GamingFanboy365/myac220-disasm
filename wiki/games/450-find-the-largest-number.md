# Find The Largest Number (FIND THE LARGEST NUMBE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 450 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 4 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 450` |

A two-card number quiz: two numbers are shown on frosted cards and the player picks the larger one
*(observed)*. This article also describes the question flow (cursor, one try, tick or cross, next
question, pause box) that most Education quizzes share; their articles link here instead of
repeating it.

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Number Sequence](452-number-sequence.md), [Missing Letters](455-missing-letters.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 450 of the bank's main switch, at 0x034B33, calls
**`findthelargestnumber_main` (0x02439B)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034B3C): the game logic runs every second frame. The twin case 550
at 0x034B41 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed, `-c 450 -f 1500` with scripted presses)*

- A title card ("Find The Largest Number") shows from about frame 25 to 175, then the first
  question: two cards side by side over a snowy village, each with one coloured digit. A pink
  pencil under a card is the cursor; it starts under the left card.
- A gives the answer under the pencil. A **right** answer enlarges the chosen card and puts a
  green tick on a flat purple strip across the bottom of the screen; a **wrong** answer puts a red
  cross on the same strip. About 100–200 frames later the screen fades and the next question
  appears. There is only one try per question: a wrong answer is not repeated.
- Unit 1 has eight questions: 1–2, 2–5, 4–2, 3–2, 1–3, 4–3, 5–4, 3–5. The first five came in
  the same order in both runs, so the order is probably fixed *(inferred)*. After the eighth an **"Achievement"** screen shows "Unit1" and a row of eight
  stars, lit for the questions answered right (a run that got questions 3, 5, 6 and 8 right showed
  stars 3, 5, 6 and 8 lit) for about 100 frames; then unit 2 starts with larger digits (6–5,
  3–7, 6–7, 7–5, 4–8 ...) *(observed, `-c 450 -f 4000` with A every 120 frames)*.
- No score, timer or question counter is shown during play. How many units there are and what
  follows the last one was not reached.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Down | move the pencil to the other card *(observed; Left from the left card wraps to the right one)* |
| Up | the same *(inferred)* |
| A | answer *(observed)* |
| B | not tried |
| Back | "paused" box with **resume** and **exit** *(observed, frame 1 400)* |

Presses during the fade between questions were ignored *(observed: two Right presses at frames
690–726 did not move the pencil of the next question)*.

## Screens and modes

Title card → eight questions (question → tick or cross → fade) → "Achievement" star screen →
next unit *(observed)*. No menu, level choice or ending was seen.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Pale blue sky with snowflakes, snowy hills, a gingerbread-style house with a
snow-covered roof behind the cards; cards with torn orange-pink edges; chunky pastel digits in a
different colour per digit.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Background music throughout: 34–59 sample starts per 250
frames over a 2 000-frame idle run, no drop-out. Channel 0 carries the effects: wave 0x0480B7 on
each D-pad press, 0x04820B on A (frame 493), 0x047565 when the pause box opens; the same three
waves were seen in the other bank-7 quizzes. The wrong answer at frame 260 started no channel-0
effect.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.
- The purple strip under the tick or cross covers the bottom of the background for the whole
  feedback time *(observed)*; whether that is intended or an emulator layer problem was not
  determined.

### Code map

*(code, bank 7)* Twenty question games of bank 7 share this quiz shell: a title card (stage 0),
units 1–3, a per-question clear of the game RAM that keeps the stage, unit, question and result
words, and the same feedback block (tick or cross banner, then the Achievement screen). Their
addresses and RAM words differ; each article lists its own.

| Routine or RAM | Address | Role |
|---|---|---|
| `findthelargestnumber_main` | 0x02439B | per-frame handler |
| `findthelargestnumber_say_number` | 0x0244E4 | say_number(table_lo, table_hi): looks up the number of the current question (0x1603) in … |
| `findthelargestnumber_input` | 0x024562 | while input is enabled (0x160B == 1): Left/Right/Up/Down (key_read_vk 0x25-0x28 newly … |
| `findthelargestnumber_question_screen` | 0x0245F4 | on a new question: blank palette, clears both TEXT maps and the sprites, palette set 6, … |
| `findthelargestnumber_unit1` | 0x0246B4 | stage 1: question_screen and two_card_question(0x88D9, 0x88F9) on the first frame (0x1600 … |
| `findthelargestnumber_next_screen` | 0x03DD78 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findthelargestnumber_feedback_update` | 0x039EC0 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findthelargestnumber_achievement_screen` | 0x039D0B | stars per unit from the result bits; A closes it |
| `findthelargestnumber_record_right_answer` | 0x039F32 | result word of the unit, one bit per right answer |
| `findthelargestnumber_finish_and_exit` | 0x039F88 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x1611] / [0x1612] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 3 units; after the third Achievement screen the game returns to the
  menu list. See Screens and modes.)
- Do the numbers grow beyond 9 in later units?
