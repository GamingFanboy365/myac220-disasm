# Missing Letters (MISSING LETTERS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 455 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 6 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 455` |

A spelling quiz: a picture and its English word with one letter blanked out; the player picks the
missing letter from four tiles *(observed)*. Question flow, feedback and "Achievement" screen as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 455 of the bank's main switch, at 0x034BA1, calls
**`missingletters_main` (0x00D6EF)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034BAA): the game logic runs every second frame. The twin case 555
at 0x034BAF runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle, scripted-press and A-every-120-frames runs as for
[Find The Largest Number](450-find-the-largest-number.md#gameplay))*

- A picture in a round frame on a pink cherry-blossom background, the word with a gap below it at
  the bottom right, and a column of four letter tiles at the right edge.
- The chosen letter drops into the gap and the word is shown with it (a wrong pick shows the
  misspelling, e.g. "brather"), then a tick or a cross.
- Unit 1 words seen: brother, teacher, ship, orange, music, pencil, lip, and "_ing" under the
  Olympic rings with tiles s, k, r, p (so most likely "ring" *(inferred)*): eight questions. After the
  "Achievement" screen, unit 2 blanks **two** letters and offers two tiles, filled one after the
  other (banana as "ba_an" with tiles a and n; cheese; sheep; dress).

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move along the letter tiles *(observed for Down; Up inferred)* |
| Left / Right | also move between tiles; Left from the top tile wraps to the bottom *(observed)* |
| A | choose the letter *(observed)* |
| Back | "paused" box; pressed during the fade between questions it was ignored *(observed, frame 1 400)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 with two blanks *(observed)*.

*(code, bank 7)* `missingletters_draw_blank_markers` (0x00EA02) blinks a marker under each open
blank: **one** blank when [0x161B] − 1 = 2, otherwise **two**. The fifth naming pass read
[0x161B] as the stage number (so "stage 2 has one blank, stages 1 and 3 two"), but in the emulator
[0x161B] is 3 through the whole of unit 1 (one blank) and 1 through unit 2 (two blanks)
*(observed with `MYAC_WATCH=161B`, A every 120 frames)*. So the one-blank unit is the first one,
as seen on screen. Unit 3 was not reached; with a value other than 3 it would have two blanks
*(inferred)*.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Pink blossom branches over a stone wall, a round white frame for the picture, small
white letter tiles.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 33–38 sample starts per 250 idle frames, no drop-out. After the
right answer (teacher) channel 0 played 0x071F4D twice (frames 561 and 651), most likely the
spoken word *(inferred)*; wrong answers started no such sample; move 0x0480B7, choose
0x04820B, pause 0x047565.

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
| `missingletters_main` | 0x00D6EF | per-frame handler |
| `missingletters_draw_background` | 0x00D84A | blank palette, clears both TEXT maps and the sprites, TEXT1 = map 0, palette set 0x14 |
| `missingletters_input` | 0x00D884 | arrow keys move the letter cursor (sfx 3; calls missingletters_cursor_limit), A answers … |
| `missingletters_play_unit` | 0x00DBFE | stages 1-3: draw_background, input, then the question routines |
| `missingletters_draw_word` | 0x00E834 | centres and draws the word; missing letters left as 11-px gaps |
| `missingletters_draw_choices` | 0x00E946 | the letter tiles, the one under the cursor highlighted |
| `missingletters_draw_blank_markers` | 0x00EA02 | blinking markers under the open blanks (one or two) |
| `missingletters_cursor_limit` | 0x00E5AE | computes the cursor position limit 0x1608 from the current word (0x1603, … *(inferred)* |
| `missingletters_next_screen` | 0x00DB3D | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `missingletters_feedback_update` | 0x038849 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `missingletters_achievement_screen` | 0x038693 | stars per unit from the result bits; A closes it |
| `missingletters_record_right_answer` | 0x0388BB | result word of the unit, one bit per right answer |
| `missingletters_finish_and_exit` | 0x038911 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x161B] | RAM | picks one or two blanks (3 in unit 1, 1 in unit 2 *(observed)*) |
| [0x161D] / [0x161E] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 3 units of 8 questions; see Screens and modes.)
