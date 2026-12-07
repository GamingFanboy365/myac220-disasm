# Hide And Seek (HIDE AND SEEK)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 468 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 18 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 468` |

A listening-and-looking quiz: a farm picture is split into two halves, an animal hides in one of
them and its call is played; the player picks the half where it hides *(observed)*. Flow and
feedback as in [Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 468 of the bank's main switch, at 0x034C93, calls
**`hideandseek_main` (0x030000)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034C9C): the game logic runs every second frame. The twin case 568
at 0x034CA1 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A farm scene divided by a dotted white line: on the left a tree house, a dirt path and a wooden
  signpost; on the right hay bales and a white fence. A pink speaker button sits on the line. A red
  dashed frame covers the chosen half (yellow while being chosen).
- An animal peeks out from behind the signpost or the hay (a rabbit, a cow, a mouse ...), and an
  animal sound starts on SPU channel 1 when the question appears.
- One of five answers in the scripted run was right (a mouse behind the signpost, left half).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | choose the half *(observed)* |
| A | answer *(observed)* |
| Back | "paused" box *(observed)* |
| — | whether a button replays the sound through the speaker was not determined |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* Bright cartoon farm with a big tree and mountains behind; small animal sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 23–45 sample starts per 250 idle frames, no drop-out.
Channel 1 played one sample per question (0x0A2D6B, 0x0A3A81, 0x0A509F, 0x0A8B01, ...; 0x0A2D6B
again for the fifth question): the animal calls *(inferred)*.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- Can the sound be replayed?
