# Missing Letters (MISSING LETTERS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 455 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 6 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 455` |

A spelling quiz: a picture and its English word with one letter blanked out; the player picks the
missing letter from four tiles *(observed)*. Question flow, feedback and "Achievement" screen as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Find The Picture](456-find-the-picture.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 455 of the bank's main switch, at 0x034BA1, calls
**`missingletters_main` (0x00D6EF)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034BAA): the game logic runs every second frame. The twin case 555
at 0x034BAF runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle, scripted-press and A-every-120-frames runs as for
[Find The Largest Number](450-find-the-largest-number.md#gameplay))*

- A picture in a round frame on a pink cherry-blossom background, the word with a gap below it at
  the bottom right, and a column of four letter tiles at the right edge.
- The chosen letter drops into the gap and the word is shown with it (a wrong pick shows the
  misspelling, e.g. "brather"), then a tick or a cross.
- Unit 1 words seen: brother, teacher, ship, orange, music, pencil, lip, and "_ing" under the
  Olympic rings with tiles s, k, r, p (so most likely "ring" *(inferred)*): eight questions. After the
  "Achievement" screen, unit 2 blanks **two** letters and offers two tiles, filled one after the
  other (banana as "ba_an" with tiles a and n; cheese; sheep; dress).

## Controls

| Button | Action |
|--------|--------|
| Up / Down | move along the letter tiles *(observed for Down; Up inferred)* |
| Left / Right | also move between tiles; Left from the top tile wraps to the bottom *(observed)* |
| A | choose the letter *(observed)* |
| Back | "paused" box; pressed during the fade between questions it was ignored *(observed, frame 1 400)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 with two blanks *(observed)*.

## Graphics

*(observed)* Pink blossom branches over a stone wall, a round white frame for the picture, small
white letter tiles.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 33–38 sample starts per 250 idle frames, no drop-out. After the
right answer (teacher) channel 0 played 0x071F4D twice (frames 561 and 651), most likely the
spoken word *(inferred)*; wrong answers started no such sample; move 0x0480B7, choose
0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many units are there?
