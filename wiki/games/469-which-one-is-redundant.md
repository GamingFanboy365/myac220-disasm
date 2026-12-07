# Which One Is Redundant (WHICH ONE IS REDUNDANT)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 469 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 19 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 469` |

A matchstick puzzle: an equation made of matches is wrong, and taking away one match makes it
right; the player picks the match that is "redundant" *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 469 of the bank's main switch, at 0x034CA9, calls
**`whichoneisredundant_main` (0x0275D8)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034CB2): the game logic runs every second frame. The twin case 569
at 0x034CB7 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A chalkboard in a market stall with a striped awning shows a seven-segment equation built from
  matches, e.g. 6 + 0 = 5, 8 + 0 = 0, 1 + 8 = 7, 1 + 7 = 2, 6 − 1 = 4. One digit has a yellow
  dashed box, and one match in it is lit red: that is the cursor.
- A removes the lit match. In 1 + 8 = 7 the scripted run took away the upper right match of the 8,
  making 1 + 6 = 7: the tick followed. Other picks gave the cross.
- In every equation seen the boxed digit is the one to change, and removing a single match makes
  the sum true (6 → 5, 8 → 0, 8 → 6, 7 → 1, 6 → 5) *(inferred from the pictures)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Up / Down | move the lit match within the boxed digit *(observed for Down and Left)* |
| A | take the lit match away *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* Wooden market stall with a red-and-cream awning, dark chalkboard, matches with red
heads.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 28–47 sample starts per 250 idle frames, no drop-out. Wrong
pick 0x082909, right pick 0x04820B, move 0x0480B7, pause 0x047565 on channel 0.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Can the cursor leave the boxed digit?
