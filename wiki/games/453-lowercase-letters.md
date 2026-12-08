# Lowercase Letters (LOWERCASE LETTERS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 453 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 2 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 453` |

The small letters a to z, shown one at a time on a cloud and drawn stroke by stroke on their own
*(observed)*. The screen, timing and controls are those of
[Uppercase Letters](451-uppercase-letters.md); only the title card ("Lowercase Letters", with
small letters around it) and the letter set differ.

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Missing Letters](455-missing-letters.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 453 of the bank's main switch, at 0x034B75, calls
**`lowercaseletters_main` (0x036596)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034B7E): the game logic runs every second frame. The twin case 553
at 0x034B83 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed: idle run `-c 453 -f 2000`, and 27 Right presses 30 frames apart, then Left, A, B and
Back)*

- 26 letters a–z; Right after z gives a again, Left steps back (c → b). In the idle run a, b, c
  and d were drawn in 2 000 frames.
- The cloud, wall, writing lines, cyan outline with stroke arrows and black fill are as in
  Uppercase Letters.

## Controls

As in [Uppercase Letters](451-uppercase-letters.md#controls): Right / Left step, A and B no
visible effect, Back opens the "paused" box *(observed)*.

## Screens and modes

Title card → letters a–z in a loop *(observed)*.

## Graphics

*(observed)* Same scenery as Uppercase Letters; letters in a rounded sans-serif shape (a
single-storey "a").

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 18–26 sample starts per 250 frames in a 2 000-frame idle run:
a quieter tune than Uppercase Letters (whose count is 29–44); no drop-out. Each letter started a
channel-0 sample when it appeared, and they are the same samples as in Uppercase Letters (a and
A both 0x04F677, b and B 0x05023B): one spoken name per letter serves both games *(inferred)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 7)* Same viewer as [Uppercase Letters](451-uppercase-letters.md#code-map), in its own
copy (letter drawn at x 0xA3, y 0x81).

| Routine | Address | Role |
|---|---|---|
| `lowercaseletters_main` | 0x036596 | per-frame handler |
| `lowercaseletters_title_card` | 0x03664F | state 0 |
| `lowercaseletters_input` | 0x03672B | as `uppercaseletters_input` |
| `lowercaseletters_letter_screen` | 0x036799 | as `uppercaseletters_letter_screen` |

## Open questions

- (Answered by the code: it does not share it; it has its own copy of the same routines, at the
  addresses above.)
