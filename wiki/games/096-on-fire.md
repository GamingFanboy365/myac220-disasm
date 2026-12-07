# On Fire (ON FIRE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 96 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 8 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 96` |

A maze game with a small white creature, blocks of green and two spiky orange objects. The goal
was not worked out in the scripted runs. Program 0x13 also runs [Soda Pop](088-soda-pop.md),
[Follow Me](095-follow-me.md), [Color Bead Loops](087-color-bead-loops.md),
[Magnet Boy](099-magnet-boy.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 96 of the program's main switch, at 0x0C3D35, calls
**`onfire_main` (0x03DAA8)**, then the frame wait with argument 2 (call at 0x0C3D3E).

## Gameplay

*(observed)*

- "LEVEL 01" banner. HUD: "LEVEL 01" at the top centre and **LIFE 05** at bottom right.
- The level is a brown dirt area inside a border of grey stones. Green tiles form a winding shape
  in the middle and two solid blocks at right; grey stones stand inside the shape, and two orange
  spiky round objects sit at the ends of its arms. A white creature with pink ears starts at the
  left edge.
- In the scripted run the creature moved right, turned black (charred), and "YOU DIED!" appeared;
  LIFE dropped by one and the level restarted from the "LEVEL 01" banner. This happened four times
  (LIFE 05 → 01) in 3 000 frames, each time shortly after Right had been held.
- Once a thin red and yellow beam was seen coming out of the creature (frame 1 875), so it can
  probably shoot or breathe fire *(inferred from the picture and the title)*.
- With no input nothing moved and LIFE stayed at 05 for 3 000 frames: there is no timer.

What kills the creature, what the green tiles and orange objects are, and how a level is won were
not determined.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move / turn the creature *(observed; short taps only turned it)* |
| A | probably fire *(inferred: the beam was seen after an A press, but not reproduced)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 01 → play → YOU DIED! → LEVEL 01 again *(observed)*. Game over at LIFE 00 and level 2 were
not reached.

## Graphics

*(observed)* A single-screen top-down level: blue-grey boulders, brown earth, bright green
studded tiles, orange spiked balls, red "LEVEL"/"LIFE" text and a pink "LEVEL 01" / "YOU DIED!"
banner. The screen fades to dark before a restart.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 110–125 sample starts per 500 frames with or without
input. Only 9–11 distinct waves, so probably a short music loop *(inferred)*. With the emulator
build that fixes the song-loop timing, a 2 700-frame run with no input started 66–80 samples per
300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all sound partway
through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- The rules: what is the goal, what kills the creature, and what does A do?
