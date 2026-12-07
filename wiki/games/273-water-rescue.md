# Water Rescue (WATER RESCUE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 273 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → VENTURE, entry 17 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 273` |

A catching game: a cruise ship is on fire, passengers jump from its windows, and the player moves
a row of lifeboats to catch them. The basic idea (catching people who jump from a burning
building) is also that of Nintendo's 1980 Game & Watch "Fire" (checked with a web search:
[Super Mario Wiki, "Fire (Game & Watch)"](https://www.mariowiki.com/Fire_%28Game_%26_Watch%29));
no link between the two was checked. Program 0x31 also runs [Cafeteria](270-cafeteria.md),
[Heroboy](276-heroboy.md), [IQ Cow](271-iq-cow.md), [Throw the Coins](285-throw-the-coins.md) and
other Mini Games.

Code entry points *(code, bank 3)*: case 273 of the program's main switch, at 0x0B3B9F, calls
**`waterrescue_main` (0x0B0000)**, then the frame wait with argument 2 (call at 0x0B3BA8).

## Gameplay

*(observed)*

- HUD: a heart with **× 8** at top left, **SCORE: 000** at top right; coloured stars and a red
  flag decorate the night sky.
- A large white and red ship with three decks of windows fills the upper half. Flames appear in
  more and more windows, and passengers (men with orange hair, women in pink) appear at the
  windows, wave, and then jump.
- Three wooden lifeboats float side by side in the water below and move together as one row.
- A jumper landing in a boat scores 1 (SCORE rose to 004 in the scripted run). A jumper who
  misses falls into the sea with a splash and the heart count drops by one (8 → 4 in 3 000
  frames).
- The sample trace of a run with no input was almost identical to the scripted run's (1 027 against
  1 028 sample starts), so the sound does not seem to depend on catches *(inferred)*.
- Game over (hearts at 0) was not reached.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the row of lifeboats *(observed)* |
| A, B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Only the play screen was seen; there is no level banner at the start.

## Graphics

*(observed)* A dark blue night sky with big coloured stars, the detailed ship in white, yellow,
red and green with small fire sprites in the windows, and a bright blue sea with the three
striped lifeboats.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 170–200 sample starts per 500 frames. The sample trace
of a run with no input was almost identical to the scripted run's, so the sound does not seem to
depend on catches *(inferred)*. With the emulator build that fixes the song-loop timing, a
2 700-frame run with no input started 96–125 samples per 300 frames from start to end, with no gap
*(observed)*. Earlier builds stopped all sound partway through this game (an emulator bug, since
fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- Does the jump rate rise with the score? What happens at 0 hearts? Are the stars in the sky
  bonuses?
