# Find The Most Heavy (FIND THE MOST HEAVY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 474 |
| Program ID | 0x73 |
| Flash bank | 7 |
| Menu path | Main menu carousel → Education, entry 24 of 41 ([docs/game-list.md](../../docs/game-list.md#education)) |
| Start it | `myac220emu ROM -c 474` |

A see-saw quiz: two animals sit on a see-saw and the player picks the heavier one, which is the one
on the lower end *(observed)*. Flow and feedback as in
[Find The Largest Number](450-find-the-largest-number.md).

Program 0x73 also runs Memory Test (listed under Mini Game → PUZZLE), [Hide And Seek](468-hide-and-seek.md), [Which One Is Redundant](469-which-one-is-redundant.md), [Find The Other Part](470-find-the-other-part.md), [Find The Figure](471-find-the-figure.md), [Tangram](472-tangram.md), [Divide Cookies Evenly](473-divide-cookies-evenly.md), [Percussion](475-percussion.md) and [What Is The Most](476-what-is-the-most.md). Bank 7 has a single `main` whose switch holds the cases of all its program IDs (0x71, 0x72 and 0x73) *(code)*.

Code entry points *(code, bank 7)*: case 474 of the bank's main switch, at 0x034D17, calls
**`findthemostheavy_main` (0x022DFC)**, then `menu_draw_battery`, sets 0x1FEE and calls `wait_frames` (0x03D83F) with
argument 2 (call at 0x034D20): the game logic runs every second frame. The twin case 574
at 0x034D25 runs no game; it sets the next catalog from [0x215B] and calls `exit_to_catalog`.

## Gameplay

*(observed; idle and scripted-press runs)*

- A see-saw with a purple stand on a big tree branch against a blue sky; one animal at each end.
  Two cyan buttons below show the two animals; a red dashed frame marks the chosen one.
- Pairs seen: monkey (low end) and panda; panda and lion (low end); elephant and giraffe (low end);
  sheep and lion. The game marked the animal on the **lower** end right each time (monkey: tick;
  panda: cross; giraffe: tick), so the task is reading the see-saw.

## Controls

| Button | Action |
|--------|--------|
| Left / Right / Down | move the frame *(observed)* |
| A | choose *(observed)* |
| Back | "paused" box *(observed)* |

## Screens and modes

Title card → questions *(observed)*. The "Achievement" screen was not reached.

## Graphics

*(observed)* Orange cartoon trees framing the screen, white clouds, grass at the bottom.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 34–59 sample starts per 250 idle frames (the same counts as
[Find The Largest Number](450-find-the-largest-number.md)), no drop-out; move 0x0480B7, choose
0x04820B, pause 0x047565.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Oddities

- In the elephant–giraffe question the see-saw is drawn with the giraffe's end down, and choosing
  the giraffe gave the tick *(observed, frames 950–1 150)*. Real animals weigh the other way: an
  African savanna elephant bull averages about 6 000 kg
  ([Wikipedia, "List of heaviest land mammals"](https://en.wikipedia.org/wiki/List_of_heaviest_land_mammals)),
  a male giraffe about 1 200 kg ([Save Giraffes Now](https://savegiraffesnow.org/how-much-do-giraffes-weigh/)).
  Within the game's own rule (the lower end is heavier) the answer is consistent; whether the
  picture was meant as a trick or is a mistake was not determined.

## Open questions

- How many questions per unit?
