# Pirate Landing (PIRATE LANDING)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 255 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → VENTURE, entry 15 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 255` |

A launch-and-upgrade game: each "day" a cannon on a raft fires a small boat out over the sea, the
distance and gold collected are counted, and between days a shop sells better ships, cannons,
masts and wheels. Program 0x21 also runs [Homeward Journey](031-homeward-journey.md),
[Minibee](053-minibee.md), [Cartoon Match](055-cartoon-match.md) and other Mini Games (Parking
Lot, Dogs, Rolling Box, Hare Fighter, Pool Party, Bubble Destroyer, Balloon Shooting, Maze
Combination, Precipice, Monkeys).

Code entry points *(code, bank 2)*: case 255 of the program's main switch, at 0x0803CF, calls
**`piratelanding_main` (0x053C99)**, then the frame wait with argument 2 (call at 0x0803DB).

## Gameplay

*(observed)*

- HUD: **DISTANCE** and a gold-coin count at top left; a parchment map at top right with a skull
  and crossbones, a dotted route from a cannon to a red X, and **DAY n**; a tall black gauge at
  the right edge (probably launch power *(inferred)*).
- Each day starts with "START". A grey cannon on a raft at the left fires a small wooden boat,
  which skims along the water. Floating coins, a spiked sea mine, a purple whale and a small green
  island were seen on the course.
- At the end of the run the screen fades and the **SHOP** parchment opens: **GOLD** at the top
  and four rows (**SHIP**, **CANNON**, **MAST**, **WHEEL**) of three items each, from plain to
  better-looking; a yellow arrow cursor; **CONTINUE** at the bottom.
- In the scripted run the totals rose to DISTANCE 12 and 6 gold over the first days and then
  stayed there; no item was bought.
- **The day number** is RAM 0x160D + 1. 0x160D only ever rises by 1, when CONTINUE is chosen in
  the shop *(code 0x053980, its only writer; observed 0 → 7 over 3 000 frames)*.
- **The font's 7 looks like a 4.** Day 7 (frame 2 625 in the explore run) reads "DAY 4": the
  game draws sprite character 0x1C + 7 = 0x23, an open-topped glyph that reads as a 4 at 1×
  *(observed in a sprite dump; the digit routine 0x06A185 computes 7 correctly)*. Probably the
  same on real hardware *(inferred)*.
- **Days 10 and up lose their tens digit** (10 shows "0", 11 "1"): the tens digit goes into
  sprite slot 91, which the map's route marker also uses every frame *(observed on a 5 000-frame
  run)*. A game bug, probably also on real hardware *(inferred)*.
- With no input the game reached the shop and stayed there.

## Controls

| Button | Action |
|--------|--------|
| A | launch / confirm in the shop *(observed: launches and CONTINUE followed A presses)* |
| D-pad | move the shop cursor *(observed)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

START → launch → SHOP → next day *(observed)*. What happens on reaching the X (a landing?) and
how many days there are were not seen.

## Graphics

*(observed)* A bright sea and sky with clouds, the cannon raft at left, coins and obstacles on the
waves; the shop is a torn parchment with a dark wooden title plate and item icons in square
frames.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 130–160 sample starts per 500 frames during play. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 75–103
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

## Open questions

- How launch power and angle are set (the gauge), what each upgrade does, and their prices.
- Is there a last day? Day counts above 12 were not tried.
