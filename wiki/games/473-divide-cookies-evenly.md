# Divide Cookies Evenly (DIVIDE COOKIES EVENLY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 473 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 23 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 473` |

A fair-shares quiz: four cookies, each cracked or cut, and the player picks the one divided into
equal parts *(observed: the evenly halved cracker was the right answer; the rule itself is
inferred)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Find The Most Heavy](474-find-the-most-heavy.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 473 of the bank's main switch, at 0x034D01, calls
**`dividecookiesevenly_main` (0x035791)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034D0A): the game logic runs every second frame. The twin case 573
at 0x034D0F runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- Four cookies in a 2 × 2 grid of cream tiles on a red checked picnic cloth: cheese crackers
  (square, rectangular, trapezoid), round biscuits and chocolate pieces (triangle, diamond,
  hexagon, oval) with crack lines or a grid of chocolate squares. A red dashed frame marks the
  chosen one.
- The frame turns yellow when a cookie is chosen. In a run pressing A every 120 frames, the
  square cracker split into two equal rectangles and an evenly gridded chocolate oval were marked
  right; a square cracker with a curved crack and a round biscuit with an off-centre crack were
  marked wrong.
- Unit 1 has eight questions, then the "Achievement" screen (as in Find The Largest Number), then
  unit 2 *(observed)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Up / Down | move the frame *(observed for Right and Down)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → 8 questions → "Achievement" → unit 2 *(observed)*.

## Graphics

*(observed)* Red-and-white checked cloth over a purple table with white stitching; detailed cookie
pictures.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 29–44 sample starts per 250 idle frames, no drop-out; move
0x0480B7, choose 0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many units are there?
