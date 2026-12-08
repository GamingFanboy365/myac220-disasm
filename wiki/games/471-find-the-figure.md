# Find The Figure (FIND THE FIGURE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 471 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 21 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 471` |

A silhouette quiz: a coloured outline of a figure is shown at the top and the player picks the card
with the same black silhouette from three *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 471 of the bank's main switch, at 0x034CD5, calls
**`findthefigure_main` (0x033D9A)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034CDE): the game logic runs every second frame. The twin case 571
at 0x034CE3 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A parchment background; at the top a figure drawn as a coloured outline (a fish, a bird, a ram, a
  rabbit). Below, three stamp-edged cards in red, green, blue or purple, each with a black
  silhouette (pineapple, fish, plane; bird, stacked rings, rabbit; elephant, ram, penguin ...). A
  white glove points at the chosen card.
- A right answer (the fish card, on the fifth question) fills the outline at the top; wrong
  answers gave the cross. Four of five answers in the scripted run were wrong.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Down | move the glove; Left from the first card wraps to the last *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

In code *(bank 7)* a game has **3 units of 8 questions**: the handler counts the question; after the
eighth it moves to the next unit and shows the Achievement screen (one star per right answer); after
the third unit's Achievement screen the game returns to the menu list (catalog + 100). A wrong
answer shows the cross and moves on to the next question; there is no second try *(code)*.

## Graphics

*(observed)* Aged-paper background; flat silhouettes on bright cards with perforated edges.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 26–50 sample starts per 250 idle frames, no drop-out. Wrong
0x082909, right 0x04820B (frame 1 234), move 0x0480B7, pause 0x047565 on channel 0.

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
| `findthefigure_main` | 0x033D9A | per-frame handler |
| `findthefigure_input` | 0x033EE4 | arrow keys move the cursor 0x1604 over three choices (mod 3), sfx 3; A and key 0x0D (port … |
| `findthefigure_draw_background` | 0x033F81 | blank palette, clears both TEXT maps and the sprites, palette set 6, TEXT1 = map 0 |
| `findthefigure_unit1` | 0x033FBB | stage 1: draw_background and question(0x967A, 0x9682) on the first frame, then input and … |
| `findthefigure_unit2` | 0x033FE3 | stage 2: as unit1 with the tables 0x968A/0x9692 |
| `findthefigure_next_screen` | 0x03DA28 | after an answer: right/wrong banner or, after the eighth question, the Achievement screen |
| `findthefigure_feedback_update` | 0x03A859 | runs the banner or Achievement overlay; game logic is skipped meanwhile |
| `findthefigure_achievement_screen` | 0x03A6A5 | stars per unit from the result bits; A closes it |
| `findthefigure_record_right_answer` | 0x03A8CB | result word of the unit, one bit per right answer |
| `findthefigure_finish_and_exit` | 0x03A921 | after the last unit: clears results, back to catalog + 100 (the menu list) |
| [0x1600] | RAM | frame counter of the current screen |
| [0x1601] | RAM | stage: 0 title card, 1–3 the units |
| [0x1602] | RAM | unit 0–2 |
| [0x1603] | RAM | question 0–7 |
| [0x160D] / [0x160E] | RAM | feedback mode (0x3F2 right, 0x3F3 wrong, 0x3F4 Achievement) / its frame counter |

## Open questions

- (Answered by the code: 8 questions per unit, 3 units; see Screens and modes.)
