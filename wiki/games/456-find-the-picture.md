# Find The Picture (FIND THE PICTURE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 456 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 7 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 456` |

A word-to-picture quiz: an English word is shown at the top and the player picks the matching one
of three pictures *(observed)*. Flow, feedback and "Achievement" screen as in
[Find The Largest Number](450-find-the-largest-number.md); the reverse task is
[Find The Word](465-find-the-word.md).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Missing Letters](455-missing-letters.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 456 of the bank's main switch, at 0x034BB7, calls
**`findthepicture_main` (0x030CF4)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034BC0): the game logic runs every second frame. The twin case 556
at 0x034BC5 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle, scripted-press and A-every-120-frames runs as for
[Find The Largest Number](450-find-the-largest-number.md#gameplay))*

- The word on a wooden sign at the top, three pictures in rounded frames below, over a sunny park.
  A pink pencil marks the chosen picture.
- A right answer first shows the picture large on a blue patterned card with the word under it,
  then the tick; a wrong one shows the cross at once.
- Unit 1 words: cheese, banana, blocks, orange, grandfather, brother, hamburger, farmer. After the
  "Achievement" screen, unit 2: doctor, dog, car, monkey, dress, ...

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Down | move the pencil; Left from the first picture wraps to the last *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box, also over the big picture card *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 *(observed)*.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* A sun rising over hills, a wooden sign for the word, cartoon pictures of food, toys
and people; the big-card screen has a blue sky with clouds and a pink-and-yellow border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 19–31 sample starts per 250 idle frames, no drop-out. Effects:
move 0x0480B7, choose 0x04820B, a word sample 0x077D57 with the big card (most likely the spoken
word *(inferred)*), pause 0x047565.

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
| `findthepicture_main` | 0x030CF4 | per-frame handler |
| `findthepicture_draw_screen` | 0x030E0F | draw_screen(n): blank palette, clears TEXT1 and the sprites, TEXT1 = map 0 / 1 / 2 by n … |
| `findthepicture_input` | 0x030EA2 | arrow keys move the cursor (sfx 3), A answers (sfx 4); key 0x0D (port C bit 12) stops … |
| `findthepicture_play_unit` | 0x03103C | stages 1-3: draw_screen(1) on the first frame, then input and question |
| `findthepicture_question` | 0x031057 | one question: picture choices and cursor 0x08; wrong → next_screen(2) and … |
| `findthepicture_next_screen` | 0x030F7B | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findthepicture_feedback_update` | 0x027F04 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findthepicture_achievement_screen` | 0x027D4E | stars per unit from the result bits; A closes it |
| `findthepicture_record_right_answer` | 0x027F76 | result word of the unit, one bit per right answer |
| `findthepicture_finish_and_exit` | 0x027FCC | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160E] / [0x160F] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 3 units of 8 questions; see Screens and modes.)
