# Find The Other Part (FIND THE OTHER PART)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 470 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 20 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 470` |

A shape-halves quiz with a moving belt: the bottom half of a shape is fixed in a frame and the
player picks its top half from pieces that scroll past *(observed)*. Compare
[Matching](464-matching.md) (left and right halves). Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 470 of the bank's main switch, at 0x034CBF, calls
**`findtheotherpart_main` (0x033216)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034CC8): the game logic runs every second frame. The twin case 570
at 0x034CCD runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A golden picture frame with a pink upper and a pale blue lower part split by a dashed line; the
  bottom half of a shape sits under the line. Top halves of several shapes ride along the line, one
  at a time in the centre.
- Right / Left slide the row by one piece (about 30 frames); A takes the centre piece and joins it
  to the bottom half.
- *(code)* The row is a carousel of **six** choices, four of them on screen. Left moves the choice
  [0x1606] up and Right down, wrapping between 5 and 0, and the slide lasts 15 game frames (30
  video frames, matching the observed time) (`findtheotherpart_step_slide_left` 0x03347E,
  `findtheotherpart_step_slide_right` 0x0335B0). A compares the choice with the question's answer:
  right plays sfx 0x78 and the completed picture blinks for 30 frames, wrong plays sfx 4
  (`findtheotherpart_check_answer` 0x0336E2, `findtheotherpart_show_right` 0x033729).
- Bottoms seen: a magenta trapezoid, a blue triangle, a yellow trapezoid, a red pentagon bottom.
  Three wrong answers gave the cross; the red top joined the red bottom into a pentagon (the run
  ended before the tick would show).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | slide the row of top halves *(observed)* |
| A | choose the centre piece *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). Right answers
set a bit in the unit's result word *(code)*.

## Graphics

*(observed)* An ornate golden frame on a wooden wall; glossy coloured geometric halves.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 49–68 sample starts per 250 idle frames, no drop-out; move
0x0480B7, choose 0x04820B, pause 0x047565.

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
| `findtheotherpart_main` | 0x033216 | per-frame handler |
| `findtheotherpart_play_unit` | 0x033368 | stages 1-3: draw_background on the first frame, input, question |
| `findtheotherpart_question` | 0x033384 | question state machine (switch on 0x1607): draw_scene, fade in, step routines; right → … |
| `findtheotherpart_step_slide_left` / `_slide_right` | 0x03347E / 0x0335B0 | steps 1/2: slide the carousel for 15 frames |
| `findtheotherpart_check_answer` | 0x0336E2 | step 4: right (sfx 0x78) or wrong (sfx 4) |
| `findtheotherpart_show_right` | 0x033729 | step 5: the completed picture blinks |
| `findtheotherpart_shuffle` | 0x0333DF | randomises the answer order of the current question with rand(6) *(inferred)* |
| `findtheotherpart_draw_background` | 0x036FA4 | clears sprites and maps, TEXT1 = map 0, palette set 0x0D, then findtheotherpart_shuffle |
| `findtheotherpart_next_screen` | 0x036E74 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findtheotherpart_feedback_update` | 0x039857 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findtheotherpart_achievement_screen` | 0x0396A1 | stars per unit from the result bits; A closes it |
| `findtheotherpart_record_right_answer` | 0x0398C9 | result word of the unit, one bit per right answer |
| `findtheotherpart_finish_and_exit` | 0x03991F | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x1606] | RAM | choice under the centre, 0–5 |
| [0x1610] / [0x1611] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- None open. (Answered: the row is an endless carousel of six choices; the choice index wraps
  between 5 and 0 *(code)*.)
