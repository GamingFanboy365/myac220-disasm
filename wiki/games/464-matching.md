# Matching (MATCHING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 464 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 15 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 464` |

A shape-halves quiz: the left half of a shape is shown and the player picks its right half from
four pieces *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md); compare
[Find The Other Part](470-find-the-other-part.md), which uses top and bottom halves.

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Find The Word](465-find-the-word.md) and [Find The Law](466-find-the-law.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 464 of the bank's main switch, at 0x034C3B, calls
**`matching_main` (0x035298)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C44): the game logic runs every second frame. The twin case 564
at 0x034C49 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A cloud-shaped glass panel split by a dashed vertical line, with the left half of a shape in it
  (a red triangle, a green hexagon, a purple circle, a blue shape ...). Four candidate halves sit in
  a bar at the bottom; a red dashed frame marks the chosen one.
- A wrong piece puts a big red X in the empty half, then the cross. The right piece slides into
  place, the shape joins up with a sparkle of stars, then the tick.
- Two of four answers in the scripted run were right (hexagon, circle).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the frame *(observed)* |
| Down | moved the frame from the first to the fourth piece *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* Sky and clouds over a green hill; glossy coloured geometric pieces.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 33–45 sample starts per 250 idle frames, no drop-out. After a
right answer channel 1 starts 0x081489 (about 55 frames after A) and 0x0969CB (about 145 frames
after); choose 0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many questions per unit?
