# Uppercase Letters (UPPERCASE LETTERS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 451 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 1 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 451` |

A letter-writing demonstration: the capital letters A to Z are shown one at a time on a cloud and
drawn stroke by stroke on their own; the player only steps through them *(observed)*. There is no
quiz and no score. [Lowercase Letters](453-lowercase-letters.md) and [Numbers](454-numbers.md)
are the same program with a different set of characters; this article describes it once.

Program 0x71 also runs [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Missing Letters](455-missing-letters.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 451 of the bank's main switch, at 0x034B49, calls
**`uppercaseletters_main` (0x03612F)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034B52): the game logic runs every second frame. The twin case 551
at 0x034B57 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed: idle run `-c 451 -f 2000`, and a run with 27 Right presses 30 frames apart, then
Left, A, B and Back)*

- Title card ("Uppercase Letters" in sparkly type on a night sky with stars and letters) until
  about frame 175.
- Then a white cloud in front of a pale green wall with a lamp post, with ruled writing lines
  across the screen. The letter appears as a cyan outline with a dashed centre line and small
  arrows showing the stroke directions.
- About 100 frames later the strokes fill in black one after another along the arrows, then the
  black letter stays for a while and the next letter appears: A at frame 196, B at 766, C at
  1 304, D at 1 714 in the idle run (roughly 400–600 frames per letter).
- Each letter starts its own sample on SPU channel 0 when it appears and again when its drawing is
  finished (A: 0x04F677 at frames 196 and 544); 26 different samples for A–Z, so most likely the
  letter's name spoken *(inferred; not listened to)*.

## Controls

| Button | Action |
|--------|--------|
| Right | next letter at once, even in the middle of the drawing; after Z comes A *(observed)* |
| Left | previous letter *(observed, C → B)* |
| A, B | no visible effect *(observed)* |
| Up / Down | restart the current letter's drawing; the input routine maps Up with Left and Down with Right to the step [0x1602], and the letter screen restarts the letter on Up/Down *(code, `uppercaseletters_input` 0x0362CA, `uppercaseletters_letter_screen` 0x036338; restart seen in an emulator watch)* |
| Back | "paused" box with **resume** and **exit** *(observed)* |

The player does not trace anything: the drawing runs by itself *(observed; no button made it
draw)*.

## Screens and modes

Title card → letters A–Z in a loop *(observed)*. No end screen.

## Graphics

*(observed)* Sky with small clouds, a pale green wall with a top rail and a grey lamp post at the
right, a pavement strip at the bottom; the cloud gently drifts; cyan letters with dashed guide
lines turning black as they are drawn.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Background music in the idle run (29–44 sample starts per 250
frames over 2 000 frames, no drop-out) plus the letter samples above; 0x047565 when the pause box
opens.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 7)* Uppercase Letters, [Lowercase Letters](453-lowercase-letters.md) and
[Numbers](454-numbers.md) are three copies of one viewer: title card (state 0), then the letter
screen (state 2).

| Routine or RAM | Address | Role |
|---|---|---|
| `uppercaseletters_main` | 0x03612F | per-frame handler |
| `uppercaseletters_title_card` | 0x0361EC | state 0, then state 2 |
| `uppercaseletters_input` | 0x0362CA | arrows set the step; exit key 0x0D |
| `uppercaseletters_letter_screen` | 0x036338 | state 2: the letter drawing and its two samples |
| [0x1600] | RAM | state (0 title, 2 letter screen) |
| [0x1602] | RAM | step (previous/next letter) |

## Open questions

- Is there any way to trace the letter yourself (the hardware has no touch input; none was found)?
- (Up and Down restart the letter *(code)*; see Controls.) No key that draws was found: the input
  routine reads only the arrows and the exit key *(code)*.
