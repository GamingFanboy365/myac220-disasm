# Learning Time (LEARNING TIME)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 463 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 14 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 463` |

A clock-reading quiz: an analogue alarm clock shows a time and the player picks the matching
digital time from three cards *(observed)*. Despite the "Learning" name it is a quiz, not one of
the card viewers ([Learning Fruits](481-learning-fruits.md) and others). Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Matching](464-matching.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 463 of the bank's main switch, at 0x034C25, calls
**`learningtime_main` (0x026EEA)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C2E): the game logic runs every second frame. The twin case 563
at 0x034C33 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A blue alarm clock in a frosted panel at the top, and three white cards with times below
  ("12:00", "9:00", "6:00" for the first clock). A red dashed frame marks the chosen card.
- A right answer clears the other two cards and leaves the chosen one in the middle, then the tick;
  a wrong answer shows the cross.
- Clocks seen: 12:00 (right), 1:00 (answered 6:00, wrong), 3:00 (right), then a yellow alarm clock
  with cards 7:00, 4:00 and 5:00. All whole hours.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Down | move the frame *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* An orange evening sky with clouds and a small house behind a hill; cards with a thin
coloured border and large black digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 19–31 sample starts per 250 idle frames (the same counts as
[Find The Picture](456-find-the-picture.md), so probably the same tune *(inferred)*), no drop-out;
move 0x0480B7, choose 0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Do later units use half hours or minutes?
