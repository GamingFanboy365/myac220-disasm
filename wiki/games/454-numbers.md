# Numbers (NUMBERS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 454 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 3 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 454` |

The digits 0 to 9, shown one at a time on a cloud and drawn stroke by stroke on their own
*(observed)*. Screen, timing and controls are those of
[Uppercase Letters](451-uppercase-letters.md); the title card says "Numbers" (digits and stars on a
night sky).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Missing Letters](455-missing-letters.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 454 of the bank's main switch, at 0x034B8B, calls
**`numbers_main` (0x0369F0)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034B94): the game logic runs every second frame. The twin case 554
at 0x034B99 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed: idle run `-c 454 -f 2000`, and 27 Right presses 30 frames apart, then Left, A, B and
Back)*

- 10 digits 0–9; Right after 9 gives 0 again, Left steps back (8 → 7). In the idle run 0, 1, 2 and
  3 were drawn in 2 000 frames.
- Each digit starts its own sample on channel 0 when it appears and again when its drawing ends
  (0: 0x063AF1 at frames 196 and 480; 7: 0x04D3FB at 1 222 and 1 442). The sample started for 5,
  0x04BE87, is the one heard after picking 5 in
  [Find The Largest Number](450-find-the-largest-number.md), so the samples are most likely the
  spoken numbers *(inferred; not listened to)*.

## Controls

As in [Uppercase Letters](451-uppercase-letters.md#controls) *(observed)*.

## Screens and modes

Title card → digits 0–9 in a loop *(observed)*.

## Graphics

*(observed)* Same scenery as Uppercase Letters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 63–85 sample starts per 250 frames in a 2 000-frame idle run,
a busier tune than the two letter games; no drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 7)* Same viewer as [Uppercase Letters](451-uppercase-letters.md#code-map), in its own
copy, for the digits.

| Routine | Address | Role |
|---|---|---|
| `numbers_main` | 0x0369F0 | per-frame handler |
| `numbers_title_card` | 0x036AA4 | state 0 |
| `numbers_input` | 0x036B80 | as `uppercaseletters_input` |
| `numbers_digit_screen` | 0x036BEE | as `uppercaseletters_letter_screen` |

## Open questions

- None beyond those of Uppercase Letters.
