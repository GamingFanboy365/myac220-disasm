# Find The Picture (FIND THE PICTURE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 456 |
| Program ID | 0x71 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 7 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 456` |

A word-to-picture quiz: an English word is shown at the top and the player picks the matching one
of three pictures *(observed)*. Flow, feedback and "Achievement" screen as in
[Find The Largest Number](450-find-the-largest-number.md); the reverse task is
[Find The Word](465-find-the-word.md).

Program 0x71 also runs [Uppercase Letters](451-uppercase-letters.md), [Lowercase Letters](453-lowercase-letters.md), [Numbers](454-numbers.md), [Find The Largest Number](450-find-the-largest-number.md), [Number Sequence](452-number-sequence.md), [Missing Letters](455-missing-letters.md) and [Find The Shape](457-find-the-shape.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 456 of the bank's main switch, at 0x034BB7, calls
**`findthepicture_main` (0x030CF4)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034BC0): the game logic runs every second frame. The twin case 556
at 0x034BC5 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle, scripted-press and A-every-120-frames runs as for
[Find The Largest Number](450-find-the-largest-number.md#gameplay))*

- The word on a wooden sign at the top, three pictures in rounded frames below, over a sunny park.
  A pink pencil marks the chosen picture.
- A right answer first shows the picture large on a blue patterned card with the word under it,
  then the tick; a wrong one shows the cross at once.
- Unit 1 words: cheese, banana, blocks, orange, grandfather, brother, hamburger, farmer. After the
  "Achievement" screen, unit 2: doctor, dog, car, monkey, dress, ...

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Down | move the pencil; Left from the first picture wraps to the last *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box, also over the big picture card *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 *(observed)*.

## Graphics

*(observed)* A sun rising over hills, a wooden sign for the word, cartoon pictures of food, toys
and people; the big-card screen has a blue sky with clouds and a pink-and-yellow border.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 19–31 sample starts per 250 idle frames, no drop-out. Effects:
move 0x0480B7, choose 0x04820B, a word sample 0x077D57 with the big card (most likely the spoken
word *(inferred)*), pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many units are there?
