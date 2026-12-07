# Polar Bear (POLAR BEAR)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 439 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 24 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 439` |

A whack-a-mole game on the ice: bears pop up out of holes in the snow and are hit with a wooden
mallet. The arcade Whac-A-Mole works the same way, with moles popping up at random to be hit with
a mallet (checked with a web search: [Wikipedia, "Whac-A-Mole"](https://en.wikipedia.org/wiki/Whac-A-Mole));
no link between the two was checked. Program 0x52 also runs [Fish Killer](430-fish-killer.md),
[Icecream](435-icecream.md), [Pinball](438-pinball.md),
[Color Stone Loops](442-color-stone-loops.md) and other Mini Games.

Code entry points *(code, bank 5)*: case 439 of the program's main switch, at 0x08FD19, calls
**`polarbear_main` (0x095A06)**, then the frame wait with argument 2 (call at 0x08FD22).

## Gameplay

*(observed)*

- "START!". HUD: **Score 0000** at top left, **Level 1** at top right, and an alarm clock with a
  long green time bar along the bottom that shrinks.
- A snowfield with blue ice holes (about seven) and blue crystals. Bears in scarves pop out of
  the holes and sink back.
- A red-and-brown wooden mallet is moved over the field. Hitting a bear shows a dazed bear with
  **+100**; SCORE went up by 100 per hit (0900 after 2 875 frames in the scripted run).
- A run with D-pad moves but no A press at all kept SCORE at 0000 for 1 500 frames, so A strikes
  *(observed)*.
- The time bar was about a third gone at frame 2 875. The end of level 1 was not reached.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the mallet; it moves freely, not only between holes *(observed)* |
| A | strike *(observed)* |
| B | not read: the input routine reads only the D-pad and A *(code, `polarbear_read_input` 0x0669D8)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START! → play *(observed)*. Level end and results were not reached.

## Graphics

*(observed)* A painted snowfield with turquoise ice holes, ice cubes and violet crystals, a wooden
signpost at top right, large cartoon bears, and purple pill-shaped HUD panels.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 140–190 sample starts per 500 frames through the
3 000-frame runs.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 5)* One small frame-loop engine shared with the other games of this group (Polar Bear,
Icecream, Happy Smile, Funny Face, Earn Stars): on entry the game RAM 0x1600.. (0x97 words) is
cleared and the random generator seeded from the frame counter [0x2044]; then every frame the
screen set-up (only while [0x1600] is 0), input, update and drawing run.

| Routine or RAM | Address | Role |
|---|---|---|
| `polarbear_main` | 0x095A06 | per-frame handler |
| `polarbear_init` | 0x095A31 | RAM clear, srand, music 15 |
| `polarbear_screen_setup` | 0x066936 | palette, TEXT layer 0 map, start-up routines, fade-in |
| `polarbear_read_input` | 0x0669D8 | reads the D-pad and A |
| `polarbear_update` | 0x066A72 | game logic step *(inferred from its place in the frame)* |
| `polarbear_draw` | 0x066997 | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |

## Open questions

- The level target, and whether some pop-ups must not be hit.
