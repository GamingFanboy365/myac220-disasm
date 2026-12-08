# Divide Cookies Evenly (DIVIDE COOKIES EVENLY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 473 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 23 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 473` |

A fair-shares quiz: four cookies, each cracked or cut, and the player picks the one divided into
equal parts *(observed: the evenly halved cracker was the right answer; the rule itself is
inferred)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 473 of the bank's main switch, at 0x034D01, calls
**`dividecookiesevenly_main` (0x035791)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034D0A): the game logic runs every second frame. The twin case 573
at 0x034D0F runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- Four cookies in a 2 × 2 grid of cream tiles on a red checked picnic cloth: cheese crackers
  (square, rectangular, trapezoid), round biscuits and chocolate pieces (triangle, diamond,
  hexagon, oval) with crack lines or a grid of chocolate squares. A red dashed frame marks the
  chosen one.
- The frame turns yellow when a cookie is chosen. In a run pressing A every 120 frames, the
  square cracker split into two equal rectangles and an evenly gridded chocolate oval were marked
  right; a square cracker with a curved crack and a round biscuit with an off-centre crack were
  marked wrong.
- Unit 1 has eight questions, then the "Achievement" screen (as in Find The Largest Number), then
  unit 2 *(observed)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Up / Down | move the frame *(observed for Right and Down)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 *(observed)*.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Red-and-white checked cloth over a purple table with white stitching; detailed cookie
pictures.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 29–44 sample starts per 250 idle frames, no drop-out; move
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
| `dividecookiesevenly_main` | 0x035791 | per-frame handler |
| `dividecookiesevenly_input` | 0x0358DB | arrow keys move the cursor (sfx 3), A answers (sfx 4); key 0x0D (port C bit 12) sets the … |
| `dividecookiesevenly_draw_background` | 0x0359ED | blank palette, clears both TEXT maps and the sprites, palette set 6, TEXT1 = map 0 |
| `dividecookiesevenly_unit1` | 0x035A27 | stage 1: draw_background and question(0x982E, 0x9836) on the first frame, then input and … |
| `dividecookiesevenly_unit2` | 0x035A4F | stage 2: as unit1 with the tables 0x983E/0x9846 |
| `dividecookiesevenly_next_screen` | 0x03DAFC | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `dividecookiesevenly_feedback_update` | 0x03AEBF | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `dividecookiesevenly_achievement_screen` | 0x03AD0B | stars per unit from the result bits; A closes it |
| `dividecookiesevenly_record_right_answer` | 0x03AF31 | result word of the unit, one bit per right answer |
| `dividecookiesevenly_finish_and_exit` | 0x03AF87 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160D] / [0x160E] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 3 units of 8 questions; see Screens and modes.)
