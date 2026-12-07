# Tangram (TANGRAM)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 472 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 22 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 472` |

A silhouette-filling puzzle: a brown outline picture made of piece-shaped slots is filled by
choosing pieces from a tray, one slot at a time *(observed)*. Unlike the classic tangram, which
uses exactly seven pieces cut from one square (five triangles, a square and a parallelogram;
[Wikipedia, "Tangram"](https://en.wikipedia.org/wiki/Tangram)), the tray here offers four shape
kinds that can be used again and again. The Mini Game "Classic Tangram" (catalog 238) is a
different program (0x23).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 472 of the bank's main switch, at 0x034CEB, calls
**`tangram_main` (0x031368)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034CF4): the game logic runs every second frame. The twin case 572
at 0x034CF9 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle run, the scripted-press run, and a 3 500-frame run alternating A and Right every
35 frames)*

- An old parchment with the outline of a sailing ship, divided into many slots (hull trapezoids,
  a mast bar, triangular and parallelogram sails). A wooden shelf at the bottom holds four pieces:
  a blue parallelogram, a red trapezoid, a yellow bar and a blue triangle. A white glove points at
  one piece.
- A sends the piece under the glove to the picture. If it fits the next slot it stays there in its
  colour; if not it fades away. The tray never runs out.
- The ship was completed at about frame 2 450: the tick, then a fade to the next picture, a flower
  in a pot built from a green parallelogram, a blue bar, a red half-disc and a pink circle.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the glove along the tray *(observed)* |
| A | use the piece *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → picture 1 (ship) → tick → picture 2 (flower) ... *(observed)*. How many pictures there
are was not determined.

## Graphics

*(observed)* Parchment with burnt edges, a dark wooden shelf, flat coloured pieces with a light
outline.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 31–55 sample starts per 250 idle frames, no drop-out. A piece
that fits plays 0x04820B, one that does not 0x082909; move 0x0480B7; pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Is the slot order fixed (bottom to top), or may a piece go to any matching slot?
- How many pictures are there?
