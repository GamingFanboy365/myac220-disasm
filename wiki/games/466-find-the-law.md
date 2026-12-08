# Find The Law (FIND THE LAW)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 466 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 17 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 466` |

A number-pattern quiz ("law" in the sense of rule): three plates of oranges follow a counting
pattern and the player picks the heap that belongs on the fourth plate *(observed)*. Flow and
feedback as in [Find The Largest Number](450-find-the-largest-number.md).

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Matching](464-matching.md) and [Find The Word](465-find-the-word.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 466 of the bank's main switch, at 0x034C67, calls
**`findthelaw_main` (0x03260D)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C70): the game logic runs every second frame. The twin case 566
at 0x034C75 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- Four plates on a shelf under bunting; the first three hold heaps of oranges, the fourth a blue
  question mark. Below, four answer boxes hold heaps of different sizes; an orange dashed frame is
  the cursor and turns red when chosen.
- The first question has one, two and three oranges; the first box was right. A right answer
  sends a sparkle to the question plate, which then holds the chosen heap, then the tick.
- Two of three answers in the scripted run were right; the third question (one, three and a larger
  heap) was answered with the fourth box and was wrong.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the frame; Left from the first box wraps to the last *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Warm orange wooden wall, green-and-white bunting, an orange ribbon at top left; pink
and white plates; olive answer boxes.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 33–45 sample starts per 250 idle frames (the same counts as
[Matching](464-matching.md)), no drop-out; move 0x0480B7, choose 0x04820B, pause 0x047565.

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
| `findthelaw_main` | 0x03260D | per-frame handler |
| `findthelaw_draw_screen` | 0x0326F1 | draw_screen(n): blank palette, clears TEXT1 and the sprites; n == 1: TEXT1 = map 1 … |
| `findthelaw_play_unit` | 0x032789 | stages 1-3: draw_screen(2) on the first frame, then input and question |
| `findthelaw_question` | 0x0327A4 | one question: the sequence (meta-sprite 0x45) with the blinking gap (0x3C), choices; … |
| `findthelaw_input` | 0x032AC5 | Up/Left and Down/Right move the cursor 0x160D (sfx 3), A answers (sfx 4); key 0x0D (port … |
| `findthelaw_next_screen` | 0x032B56 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findthelaw_feedback_update` | 0x037EA7 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findthelaw_achievement_screen` | 0x037CF1 | stars per unit from the result bits; A closes it |
| `findthelaw_record_right_answer` | 0x037F19 | result word of the unit, one bit per right answer |
| `findthelaw_finish_and_exit` | 0x037F6F | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160F] / [0x1610] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- Do later questions use other kinds of rule (falling counts, other objects)?
