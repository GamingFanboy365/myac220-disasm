# Find The Shape (FIND THE SHAPE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 457 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 8 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 457` |

A shape-matching quiz: a round temple door opens to show a shaped hole, and the player picks the
object of the same shape from three *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Missing Letters](455-missing-letters.md) and [Find The Picture](456-find-the-picture.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 457 of the bank's main switch, at 0x034BCD, calls
**`findtheshape_main` (0x00F86A)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034BD6): the game logic runs every second frame. The twin case 557
at 0x034BDB runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A golden round door with a carved frame in a purple stone wall; its two halves slide apart to
  show a dark hole (triangle, circle, fan, oval, ring ...). A bar at the bottom holds three small
  objects (for the triangle: a green heart, a blue ball, a yellow triangle); a white glove points
  at one.
- Presses made while the door is still opening are ignored (the first A, at frame 260, came during
  the opening).
- A wrong answer shows the cross on the purple strip. A right answer flies the object into the
  hole, where it fits with a sparkle (a pink gem into the fan-shaped hole, a red square into the
  square hole), the door closes, and the tick follows *(observed in a run with A every 120
  frames)*.
- Unit 1 has eight holes (triangle, circle, fan, oval, ring, heart, square, rectangle), then the
  "Achievement" screen; in unit 2 the bar offers **five** objects instead of three (trapezoid,
  diamond, pentagon, four-leaf, square, star holes seen).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the glove *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 with five choices *(observed)*.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Ornate golden door with turquoise rings and blue gems, purple brick walls; the
objects are small gems, fruit and toys.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 29–45 sample starts per 250 idle frames, no drop-out. A wrong
answer starts 0x082909 on channel 0 about 25 frames after A (also heard for wrong answers in
[Which One Is Redundant](469-which-one-is-redundant.md), [Find The Figure](471-find-the-figure.md)
and [Tangram](472-tangram.md)).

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
| `findtheshape_main` | 0x00F86A | per-frame handler |
| `findtheshape_input` | 0x00F9B5 | arrow keys move the cursor 0x1604 (wrapping with mod_s16), sfx 3; A and key 0x0D (port C … |
| `findtheshape_draw_background` | 0x00FA52 | blank palette, clears both TEXT maps and the sprites, sprite_set_global_blend(1), palette … |
| `findtheshape_unit1` | 0x00FA91 | stage 1: draw_background and question(0x8FB3, 0x8FC3, 0x8FBB) on the first frame, then … |
| `findtheshape_unit2` | 0x00FABF | stage 2: as unit1 with the tables 0x8FCB/0x8FDB/0x8FD3 |
| `findtheshape_next_screen` | 0x03DF1F | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findtheshape_feedback_update` | 0x03B1F2 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findtheshape_achievement_screen` | 0x03B03E | stars per unit from the result bits; A closes it |
| `findtheshape_record_right_answer` | 0x03B264 | result word of the unit, one bit per right answer |
| `findtheshape_finish_and_exit` | 0x03B2BA | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160E] / [0x160F] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 3 units of 8 questions; see Screens and modes.)
