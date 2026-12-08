# Find The Most Heavy (FIND THE MOST HEAVY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 474 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 24 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 474` |

A see-saw quiz: two animals sit on a see-saw and the player picks the heavier one, which is the one
on the lower end *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 474 of the bank's main switch, at 0x034D17, calls
**`findthemostheavy_main` (0x022DFC)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034D20): the game logic runs every second frame. The twin case 574
at 0x034D25 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A see-saw with a purple stand on a big tree branch against a blue sky; one animal at each end.
  Two cyan buttons below show the two animals; a red dashed frame marks the chosen one.
- Pairs seen: monkey (low end) and panda; panda and lion (low end); elephant and giraffe (low end);
  sheep and lion. The game marked the animal on the **lower** end right each time (monkey: tick;
  panda: cross; giraffe: tick), so the task is reading the see-saw.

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

*(observed)* Orange cartoon trees framing the screen, white clouds, grass at the bottom.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 34–59 sample starts per 250 idle frames (the same counts as
[Find The Largest Number](450-find-the-largest-number.md)), no drop-out; move 0x0480B7, choose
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
| `findthemostheavy_main` | 0x022DFC | per-frame handler |
| `findthemostheavy_input` | 0x022F46 | arrow keys move the cursor 0x1604 over three choices (mod 3) with sfx 3, A answers (sfx … |
| `findthemostheavy_draw_background` | 0x023036 | blank palette, clears both TEXT maps and the sprites, palette set 0x0F, TEXT1 = map 0 |
| `findthemostheavy_unit1` | 0x023070 | stage 1: draw_background and balance_question(0x9870, 0x9878, 0x98E0, 0x9930) on the … |
| `findthemostheavy_unit2` | 0x0230A4 | stage 2: as unit1 with scales_question and the tables 0x9880/0x9888/0x98F0/0x98A0/0x9930 |
| `findthemostheavy_next_screen` | 0x03D880 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findthemostheavy_feedback_update` | 0x03A1F3 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findthemostheavy_achievement_screen` | 0x03A03F | stars per unit from the result bits; A closes it |
| `findthemostheavy_record_right_answer` | 0x03A265 | result word of the unit, one bit per right answer |
| `findthemostheavy_finish_and_exit` | 0x03A2BB | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x1610] / [0x1611] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Oddities

- In the elephant–giraffe question the see-saw is drawn with the giraffe's end down, and choosing
  the giraffe gave the tick *(observed, frames 950–1 150)*. Real animals weigh the other way: an
  African savanna elephant bull averages about 6 000 kg
  ([Wikipedia, "List of heaviest land mammals"](https://en.wikipedia.org/wiki/List_of_heaviest_land_mammals)),
  a male giraffe about 1 200 kg ([Save Giraffes Now](https://savegiraffesnow.org/how-much-do-giraffes-weigh/)).
  Within the game's own rule (the lower end is heavier) the answer is consistent; whether the
  picture was meant as a trick or is a mistake was not determined.

## Open questions

- (Answered by the code: 8 questions per unit, 3 units; see Screens and modes.)
