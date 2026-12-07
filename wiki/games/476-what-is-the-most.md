# What Is The Most (WHAT IS THE MOST)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 476 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 26 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 476` |

A counting quiz: a panel shows a mix of two kinds of object and the player picks the kind there
are more of *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md) and [Percussion](475-percussion.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 476 of the bank's main switch, at 0x034D43, calls
**`whatisthemost_main` (0x0337ED)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034D4C): the game logic runs every second frame. The twin case 576
at 0x034D51 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A rounded white panel over a snowy village holds a scatter of objects; two round buttons below it
  show one of each kind; a pink pencil marks the chosen button, which gets a cyan ring when chosen.
- Questions seen: two cars and one teddy bear; four cars and two apples; five bananas and four
  bears; five apples and three pencils. The game's answers matched a count of the objects each
  time (bear and apple wrong, banana and apple right).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the pencil *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* The snowy village of Find The Largest Number in brighter colours, with a big lilac
panel; small toy and fruit sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 17–25 sample starts per 250 idle frames, no drop-out. Wrong
0x082909, right 0x04820B, move 0x0480B7, pause 0x047565 on channel 0.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Are there ever more than two kinds, or ties?
