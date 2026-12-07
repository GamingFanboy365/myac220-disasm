# Find The Law (FIND THE LAW)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 466 |
| Program ID | 0x72 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 17 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 466` |

A number-pattern quiz ("law" in the sense of rule): three plates of oranges follow a counting
pattern and the player picks the heap that belongs on the fourth plate *(observed)*. Flow and
feedback as in [Find The Largest Number](450-find-the-largest-number.md).

Program 0x72 also runs [Colors](458-colors.md), [Find The Differences](459-find-the-differences.md), [Learning Rhythm](462-learning-rhythm.md), [Learning Time](463-learning-time.md), [Matching](464-matching.md) and [Find The Word](465-find-the-word.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 466 of the bank's main switch, at 0x034C67, calls
**`findthelaw_main` (0x03260D)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C70): the game logic runs every second frame. The twin case 566
at 0x034C75 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- Four plates on a shelf under bunting; the first three hold heaps of oranges, the fourth a blue
  question mark. Below, four answer boxes hold heaps of different sizes; an orange dashed frame is
  the cursor and turns red when chosen.
- The first question has one, two and three oranges; the first box was right. A right answer
  sends a sparkle to the question plate, which then holds the chosen heap, then the tick.
- Two of three answers in the scripted run were right; the third question (one, three and a larger
  heap) was answered with the fourth box and was wrong.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the frame; Left from the first box wraps to the last *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* Warm orange wooden wall, green-and-white bunting, an orange ribbon at top left; pink
and white plates; olive answer boxes.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 33–45 sample starts per 250 idle frames (the same counts as
[Matching](464-matching.md)), no drop-out; move 0x0480B7, choose 0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Do later questions use other kinds of rule (falling counts, other objects)?
