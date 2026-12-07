# Color Stone Loops (COLOR STONE LOOPS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 442 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → RELAX, entry 25 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 442` |

A marble-chain shooter: a chain of red and green marbles rolls along a winding track towards a
hole, and a shooter at the bottom of the screen fires marbles straight up into the chain to clear
groups of one colour. This is the mechanic of PopCap's Zuma (checked with a web search:
[Wikipedia, "Zuma (video game)"](https://en.wikipedia.org/wiki/Zuma_(video_game))); no link
between the two was checked. [Color Bead Loops](087-color-bead-loops.md) (program 0x13, bank 1)
has a similar name and the same genre, but a different layout (a turning shooter in the middle of a
spiral); whether they share code or graphics was not checked. Program 0x52 also runs
[Fish Killer](430-fish-killer.md), [Icecream](435-icecream.md), [Pinball](438-pinball.md),
[Polar Bear](439-polar-bear.md) and other Mini Games.

Code entry points *(code, bank 5)*: case 442 of the program's main switch, at 0x08FD5B, calls
**`colorstoneloops_main` (0x07B02E)**, then the frame wait with argument 2 (call at 0x08FD64).

## Gameplay

*(observed)*

- HUD strip along the top: **LEVEL01**, **NEXT** with the colour of the next marble and a cyan bar
  that grew slowly during play, and **SCORE** (four digits). What the bar measures was not
  determined; level progress is a guess *(inferred)*.
- The track is one long sandy groove that winds across the screen in S-bends. The chain enters at
  the right edge near the top and ends at a dark spider-like hole at the bottom right.
- Only two marble colours, red and green, were seen in level 1. A few marbles carry a symbol, and
  one blue marble with a symbol appeared; these are probably special marbles *(inferred)*. Their
  effects were not determined.
- The shooter, a grey creature at the bottom edge, holds the current marble and shows a vertical
  aiming line in that marble's colour. It slides along the bottom edge and always fires straight up.
- Cleared groups scored **+012**, **+018** and **+024**, shown at the spot. In the scripted run the
  score reached 0230 at frame 2 875, still on level 1.
- With no input after the start, the chain reached the hole around frame 2 250; the screen dimmed
  near frame 2 500 and by frame 2 750 level 1 had restarted with SCORE 0000. No lives counter or
  game-over text was seen, so how many tries the player has was not determined.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the shooter along the bottom edge *(observed)* |
| A | fire the marble *(observed)* |
| B, Up, Down | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play starts straight on LEVEL01 → the chain rolls in. Losing (chain in the hole) dims the screen
and restarts level 1 with the score at zero *(observed)*. Level clear was not reached.

## Graphics

*(observed)* A sandy maze-like track cut into a dirt background, with flowers, a tree stump,
palm leaves at the right, a wooden fence along the bottom, glossy red and green marbles, and the
spider hole drawn in dark grey with red markings.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* A 2 700-frame run with no input, using the
emulator build that fixes the song-loop timing, started 52–67 samples per 300 frames from start to
end, with no gap. Earlier builds stopped all sound after about frame 500 in this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- The shooter fires only vertically, so aiming is by position, not angle *(observed)*.

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `colorstoneloops_main` | 0x07B02E | per-frame handler |
| `colorstoneloops_init` | 0x07B081 | on entry: five resource pointers, system_init, sub_07B13A, start values 0x1600–0x1604 and 0x1977–0x197D |

## Open questions

- The meaning of the NEXT bar, the special marbles' effects, how many levels there are, and
  whether there is a game-over screen.
- What B does.
