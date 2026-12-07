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

## Graphics

*(observed)* Ornate golden door with turquoise rings and blue gems, purple brick walls; the
objects are small gems, fruit and toys.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 29–45 sample starts per 250 idle frames, no drop-out. A wrong
answer starts 0x082909 on channel 0 about 25 frames after A (also heard for wrong answers in
[Which One Is Redundant](469-which-one-is-redundant.md), [Find The Figure](471-find-the-figure.md)
and [Tangram](472-tangram.md)).

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many units are there?
