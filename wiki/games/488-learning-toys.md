# Learning Toys (LEARNING TOYS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 488 |
| Program ID | 0x62 |
| Flash bank | 6 |
| Menu path | Main menu carousel → Education, entry 34 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 488` |

A picture-card viewer with ten cards: doll, balloon, yo-yo, robot, kite, ball, scooter, puzzle, blocks, popgun *(observed)*. It works exactly like
[Learning Fruits](481-learning-fruits.md), which describes the screen, controls and sound; only
the title card, the cards and the background differ.

Program 0x62 also runs [Learning Fruits](481-learning-fruits.md), [Learning Food](482-learning-food.md), [Learning Animals](483-learning-animals.md), [Learning Clothes](484-learning-clothes.md), [Learning Sports](485-learning-sports.md), [Learning Vegetables](486-learning-vegetables.md), [Learning Body](487-learning-body.md), [Learning Family](489-learning-family.md), [Learning Occupation](490-learning-occupation.md) and [Learning Transportation](491-learning-transportation.md). Bank 6 has a single `main` whose switch holds the cases of all its program IDs (0x61, 0x62 and 0x63) *(code)*.

Code entry points *(code, bank 6)*: case 488 of the bank's main switch, at 0x034A5C, calls
**`learningtoys_main` (0x0373C9)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03ADB4) with
argument 2 (call at 0x034A65): the game logic runs every second frame. The twin case 588
at 0x034A6A runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed, `-c 488 -f 1650` with A, 25 Right presses 50 frames apart, Left and Back)*

- Title card "Learning Toys" until about frame 175, then the ten cards in the order above; Right after the
  tenth gives the first again, Left steps back.
- Each card starts its own word sample on SPU channel 0 when it appears, as in Learning Fruits.
- The card labelled **scooter** shows a skateboard: a deck on four wheels with no handlebar
  *(observed, frame 550)*. A kick scooter has a handlebar, deck and wheels
  ([Wikipedia, "Kick scooter"](https://en.wikipedia.org/wiki/Kick_scooter)); a skateboard is a
  board on four wheels without one ([Wikipedia, "Skateboard"](https://en.wikipedia.org/wiki/Skateboard)).

## Controls

As in [Learning Fruits](481-learning-fruits.md#controls): Right next card, Left previous card, A
repeats the word, Back opens the "paused" box *(observed)*.

## Screens and modes

Title card → card viewer, wrapping round *(observed)*.

## Graphics

*(observed)* Background: teal and orange wave pattern. Frame, word bar and arrow buttons as in Learning Fruits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Background music through the whole run; arrow click 0x04ADB0
and pause sound 0x03E8E6 as in Learning Fruits.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 6)* This game's copy of the Learning card engine; RAM layout and sub-states as in
[Learning Fruits](481-learning-fruits.md#code-map). Up acts like Left and Down like Right; B is not
read *(code)*.

| Routine | Address | Role |
|---|---|---|
| `learningtoys_main` | 0x0373C9 | per-frame handler |
| `learningtoys_title` | 0x03746F | state 0: title card |
| `learningtoys_viewer` | 0x0374D1 | state 1: card viewer |
| `learningtoys_input` | 0x0376AB | arrows, A, exit key |
| `learningtoys_card_update` | 0x03752A | card sub-states 0–4 |

## Open questions

- See [Learning Fruits](481-learning-fruits.md#open-questions).
