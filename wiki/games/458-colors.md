# Colors (COLORS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 458 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 9 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 458` |

A colour quiz: an object is shown in a speech-bubble frame and the player picks its colour from
paint swatches *(observed)*. Flow, feedback and "Achievement" screen as in
[Find The Largest Number](450-find-the-largest-number.md). Not to be confused with
[Learning Colors](494-learning-colors.md), a card viewer.

Program 0x72 also runs [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Matching](464-matching.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 458 of the bank's main switch, at 0x034BE3, calls
**`colors_main` (0x025EE8)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034BEC): the game logic runs every second frame. The twin case 558
at 0x034BF1 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle, scripted-press and A-every-120-frames runs as for
[Find The Largest Number](450-find-the-largest-number.md#gameplay))*

- A large object in a pink speech-bubble shape at the left, and a column of three white buttons at
  the right, each with a brush stroke of one colour; a pink pencil marks the chosen one.
- Unit 1 objects: apple (blue, red, pink), watermelon (green, yellow, purple), balloon (red, blue,
  brown), banana, onion, ink bottle, cloud, peach. The answers looked for are the obvious ones: a
  cloud with white chosen gave a tick *(observed)*.
- After the "Achievement" screen, unit 2 shows two-coloured clothes (red dress with white dots,
  purple-and-green scarf, brown striped socks, shoes, mittens, hoodie, shirt, cap) with **four**
  swatches. Whether one or both colours must be picked was not determined (one tick seen, for the
  socks).

## Controls

| Button | Action |
|--------|--------|
| Up / Down, Left / Right | move the pencil; Left from the top wraps to the bottom *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 with four swatches *(observed)*.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Pastel sky with a rainbow, clouds and curly vines; the object sits in a pink bubble;
swatches are rough brush strokes.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 38–47 sample starts per 250 idle frames, no drop-out; move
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
| `colors_main` | 0x025EE8 | per-frame handler |
| `colors_draw_background` | 0x026032 | blank palette, clears TEXT1 and the sprites, TEXT1 = map 0 with palette set 6 |
| `colors_input` | 0x026065 | arrow keys move the cursor 0x1604 (sfx 3), A answers (sfx 4); key 0x0D (port C bit 12) … |
| `colors_play_unit` | 0x02613A | stages 1-3: draw_background on the first frame, input, then question_a or question_b … |
| `colors_question_a` | 0x0261AE | question type 1: draws the colour items (meta-sprites 0x4B, 0x08 cursor, ...), fades in; … |
| `colors_next_screen` | 0x02664B | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `colors_feedback_update` | 0x0381DD | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `colors_achievement_screen` | 0x038027 | stars per unit from the result bits; A closes it |
| `colors_record_right_answer` | 0x03824F | result word of the unit, one bit per right answer |
| `colors_finish_and_exit` | 0x0382A5 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1601] | RAM | frame counter of the current screen |
| [0x1600] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x1611] / [0x1612] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- In unit 2, must the player pick both colours of a two-coloured object?
