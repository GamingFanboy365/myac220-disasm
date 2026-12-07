# Find The Other Part (FIND THE OTHER PART)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 470 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 20 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 470` |

A shape-halves quiz with a moving belt: the bottom half of a shape is fixed in a frame and the
player picks its top half from pieces that scroll past *(observed)*. Compare
[Matching](464-matching.md) (left and right halves). Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 470 of the bank's main switch, at 0x034CBF, calls
**`findtheotherpart_main` (0x033216)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034CC8): the game logic runs every second frame. The twin case 570
at 0x034CCD runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A golden picture frame with a pink upper and a pale blue lower part split by a dashed line; the
  bottom half of a shape sits under the line. Top halves of several shapes ride along the line, one
  at a time in the centre.
- Right / Left slide the row by one piece (about 30 frames); A takes the centre piece and joins it
  to the bottom half.
- Bottoms seen: a magenta trapezoid, a blue triangle, a yellow trapezoid, a red pentagon bottom.
  Three wrong answers gave the cross; the red top joined the red bottom into a pentagon (the run
  ended before the tick would show).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | slide the row of top halves *(observed)* |
| A | choose the centre piece *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* An ornate golden frame on a wooden wall; glossy coloured geometric halves.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 49–68 sample starts per 250 idle frames, no drop-out; move
0x0480B7, choose 0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Is the row of pieces endless (wrapping) or does it stop at the ends?
