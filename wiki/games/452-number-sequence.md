# Number Sequence (NUMBER SEQUENCE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 452 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 5 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 452` |

A fill-the-gap number quiz: a picket fence numbered 1 to 9 has two numbers missing, a cloud shows
one number, and the player puts it into the right gap *(observed)*. Question flow, feedback and
the "Achievement" screen are those of [Find The Largest Number](450-find-the-largest-number.md).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Missing Letters](455-missing-letters.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 452 of the bank's main switch, at 0x034B5F, calls
**`numbersequence_main` (0x02563D)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034B68): the game logic runs every second frame. The twin case 552
at 0x034B6D runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; runs as in [Find The Largest Number](450-find-the-largest-number.md#gameplay): idle,
scripted presses, and A every 120 frames for 4 000 frames)*

- Title card "Number Sequence" (numbers on a wooden board), then a meadow with a windmill. Along the
  bottom a fence of nine pastel pickets carries the numbers 1–9 with two pickets blank; a pink
  cloud near the top shows the number to place. The cursor is a highlighted blank picket.
- A drops the cloud number into the selected gap: a tick if it belongs there, a cross if not; one
  try per question. First questions: 6 (gaps at 3 and 6), 2 (gaps at 2 and 7), 7, 8, 7, 3.
- Unit 1 has eight questions with the fence counting up 1–9; after the "Achievement" screen
  ("Unit1", eight stars) unit 2 uses a fence counting **down** 9–1 *(observed in the 4 000-frame
  run)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose the gap *(observed)* |
| A | place the number *(observed)* |
| Back | "paused" box *(observed)* |
| Up / Down / B | no effect seen / not tried |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 (descending fence) *(observed)*.

## Graphics

*(observed)* Blue sky, rolling green hills, a red-roofed windmill, a pink-edged cloud with the
number; the fence pickets are pastel with large coloured digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 17–25 sample starts per 250 frames over 2 000 idle frames, no
drop-out; channel-0 effects as in Find The Largest Number (0x0480B7 move, 0x047565 pause).

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many units are there?
