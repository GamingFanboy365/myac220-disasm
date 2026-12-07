# Darts

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 27 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 6 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 127 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 27` |
| Start at the settings screen | `myac220emu ROM -c 127` |

Darts at a board on a pub wall, with a 301 or 501 count-down event.

Code entry points *(code, bank 0)*: dispatch slot 27 → 0x0A17DF, which calls **0x0A6386**
(per-frame routine) and then the frame wait 0x0A6E50 with argument 1 (every frame; 384 catalog
reads in 400 frames *(observed)*). Settings slot 127 → 0x0A17ED → **0x09D098**.

## Gameplay

*(observed)*

- "1p play" is shown, then a large dart sweeps around the board while a small yellow cross-hair on
  the board marks the aim.
- A POWER gauge at the bottom fills and empties.
- A thrown dart sticks in the board and its score is shown in the 1P box (a 17 was hit in one run;
  the box then read "1P: 17").
- Two score boxes, **1P** and **2P**, each start at 301 (the default event). Who plays 2P (the
  computer or a second human taking turns) was not seen.
- Three spare darts lie at the bottom left.

## Controls

| Button | Action |
|--------|--------|
| A | starts the power gauge; a throw happened when A was held for about 60 frames and released (frames 540–600 after a tap at 500). Shorter presses, and a 40-frame hold, did not throw *(observed)*. The exact rule is not known |
| Left, Up | no visible effect during the aim *(observed, short tests)* |

## Settings screen

Title "DARTS SETTINGS" *(observed)*: **SELECT EVENT** with two lines, **301** and **501**. Up/Down
move the highlight; Right does nothing. A starts the game.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x09D879; the game
reads RAM 0x0001 at 0x0A627F (same marker scheme as Tennis). Whether 501 sets the starting score
was not checked.

## Screens and modes

Settings → "1p play" → aim and throw *(observed)*. Turn change, checkout and the end of the game
were not reached.

## Graphics

*(observed)* A wooden pub wall with "DARTS" at the top, a dartboard with numbers, two black score
boards, bottles and glasses on a shelf, a large dart sprite used for aiming and flight, and the
POWER gauge drawn like a dart.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 27`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 66 distinct sprite images (2-bpp 6, 4-bpp 32,
6-bpp 28; most common sizes 64×64 (16), 8×16 (8), 16×16 (7)), 1 layer image and 2 meta-sprites. The
run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Background music throughout: the recorded level stays
steady for the whole 35 s run, with many repeating samples from frame 15 (for example waves
0x16CA42, 0x171CD2, 0x175018). Throw and hit effects were not separated from the music.

## Unused content

None found yet. Checked: both events are selectable. The 2P score box is drawn in a one-player
start; whether a second human can play was not checked.

## Notes for ports

- Logic every frame (wait argument 1).
- The throw depends on how A is held and released, not on a single press.
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

## Open questions

- The exact throw input: what starts the gauge, what releases the dart, and what decides where
  it lands (the cross-hair position at release, the gauge level, or both)?
- Is 2P the computer?
- Does the game enforce a finishing rule at zero?
