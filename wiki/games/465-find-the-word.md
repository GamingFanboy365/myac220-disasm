# Find The Word (FIND THE WORD)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 465 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 16 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 465` |

A picture-to-word quiz: a picture is shown and the player picks its English word from three
*(observed)*. It is the reverse of [Find The Picture](456-find-the-picture.md). Flow and feedback
as in [Find The Largest Number](450-find-the-largest-number.md).

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Matching](464-matching.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 465 of the bank's main switch, at 0x034C51, calls
**`findtheword_main` (0x03067B)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C5A): the game logic runs every second frame. The twin case 565
at 0x034C5F runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A picture in a cream panel at the left and three word buttons at the right; a pink pencil marks
  the chosen word.
- Questions seen: an orange (grapes / orange / pineapple), a monkey (monkey / cow / Frog), a swimmer
  (skiing / bowling / swimming), a hand (hand / foot / fist), toy blocks (puzzle / blocks / kite).
- A right answer (swimming) showed the picture large with the word on a blue card for about 200
  frames, a word sample playing twice, then the tick.

## Controls

| Button | Action |
|--------|--------|
| Up / Down, Left / Right | move the pencil; Left from the top wraps to the bottom *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* A sunny meadow with orange-roofed huts; words in a dark serif type on white pill
buttons.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 28–43 sample starts per 250 idle frames, no drop-out.
"swimming" started 0x07FD3F twice on channel 0 with the big card (most likely the spoken word
*(inferred)*).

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
| `findtheword_main` | 0x03067B | per-frame handler |
| `findtheword_draw_screen` | 0x03079C | draw_screen(n): blank palette, clears TEXT1 and the sprites, then TEXT1 = map 0 / 1 / 2 … |
| `findtheword_input` | 0x03082A | arrow keys move the cursor (sfx 3), A answers (sfx 4); key 0x0D (port C bit 12) fades out … |
| `findtheword_play_unit` | 0x0309C4 | stages 1-3: draw_screen(1) on the first frame (0x1600 == 0), then input and question |
| `findtheword_question` | 0x0309DF | one question: picture and word choices (palette sets 0xF9/0xFE), cursor 0x08; wrong → … |
| `findtheword_next_screen` | 0x030903 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findtheword_feedback_update` | 0x039521 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findtheword_achievement_screen` | 0x03936B | stars per unit from the result bits; A closes it |
| `findtheword_record_right_answer` | 0x039593 | result word of the unit, one bit per right answer |
| `findtheword_finish_and_exit` | 0x0395E9 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160F] / [0x1610] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Oddities

- "Frog" is the only word seen with a capital letter (the other words are lower case) *(observed)*.

## Open questions

- (Answered by the code: 8 questions per unit, 3 units; see Screens and modes.)
