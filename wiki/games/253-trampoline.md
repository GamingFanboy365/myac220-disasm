# Trampoline

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 253 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Main menu carousel, entry 9 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 353 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 253` |
| Start at the settings screen | `myac220emu ROM -c 353` |

A trampoline routine: bounce higher with timed Up presses and enter button sequences in the air.
Program 0x23 also holds Fishing and several Mini Game entries
([docs/game-list.md](../../docs/game-list.md)).

Code entry points *(code, bank 2)*:

- Start-up copies the hand-off catalog word 0x0412 to RAM 0x214F at 0x083EAF.
- The main loop calls the getter 0x085832 at 0x080180, checks the value against 0x16F and jumps
  through the table at CPU 0x8194 (bank 2). Slot 253 lands on 0x0803B0, which calls
  **0x04A5E6** (per-frame routine) and then the frame wait 0x085C3C with argument 1. The getter
  is read 284 times in 300 frames, i.e. every frame *(observed)*.
- The settings screen runs in bank 0: slot 353 → 0x0A1902 → **0x0984A2**.

## Gameplay

*(observed)*

- The gymnast stands on a trampoline in an arena; "GO!" starts the routine. A height readout in
  metres sits at top left ("0.00m", reaching "5.20m" in one run).
- A purple Up arrow appears beside the trampoline bed. Pressing Up as it shows makes the gymnast
  bounce; the camera scrolls up with the jump, to a big screen and banners above the arena.
- While in the air a short column of button icons appears beside the gymnast (for example B, B, Up
  or B, A, A). Entering it seems to perform a trick *(inferred)*.
- Ratings appear in coloured text: "BAD", "MISS", "GOOD" (seen at least "BAD" and "MISS").
- After a fixed time "FINISH!" appears and then **SCORE** with a value (3.00 in one run with
  rough inputs).

## Controls

| Button | Action |
|--------|--------|
| Up | bounce, when the purple arrow is shown at the bed *(observed)* |
| A, B, Up (in the air) | enter the button sequence shown beside the gymnast *(inferred from the prompts; the scripted presses were not timed to them)* |
| Left / Right / Down | no clear effect *(observed)* |

## Settings screen

Title "TRAMPOLINE SETTINGS" *(observed)*: **CHOOSE CHARACTER**, four gymnasts in a row (a fair-haired
boy, a girl with a green cap, a spiky-haired boy and a girl with a coloured cap). The selected
one is drawn larger. A starts the routine. The girl with the coloured cap was the one drawn in
play after that character was chosen *(observed)*. Two of these four figures are also the two characters of
Fishing *(observed)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x098EDC (bank 0);
the game reads RAM 0x0001 at 0x04A6C1 (bank 2). Same marker scheme as Tennis.

## Screens and modes

Settings → GO! → routine → FINISH! → SCORE *(observed)*. What follows the score (retry, menu) was
not reached.

## Graphics

*(observed)* An indoor arena drawn tall enough to scroll vertically: the trampoline and a red
floor, seating, a video screen and coloured banners with stars, and national flags higher up.
Sprites: the gymnast, the button prompts, the purple Up arrow, rating texts and a blue height
panel.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 253`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 215 distinct sprite images (2-bpp 18, 4-bpp
52, 6-bpp 145; most common sizes 64×8 (88), 64×32 (27), 16×16 (18)), 21 layer images and 19
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Background music throughout (wave 0x11D058, about
188 frames long, restarted 12 times in 40 s), with bounce and prompt effects (0x1213BA, 0x1230E2)
and a longer sample near FINISH! (0x0F8AD0).

## Unused content

None found yet. Checked: all four characters are selectable.

## Notes for ports

- Logic every frame (wait argument 1).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378; the settings code runs in
  bank 0 before the bank switch, so the block survives the jump (RAM is not cleared across it,
  see [docs/menu.md](../../docs/menu.md)).

## Open questions

- How is the score computed (height, tricks, ratings)?
- How long is a routine, and does the character choice change anything besides the sprite?
