# Forest Adventure (FOREST ADVENTURE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 251 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 14 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 251` |

A side-view jungle platform game with a white-haired gnome-like hero in a pointed hat. Program
0x11 also runs [Gather Eggs](052-gather-eggs.md), [Pair Match](043-pair-match.md),
[Brick Blaster](050-brick-blaster.md), [Paper Planes](261-paper-planes.md), Elvish Boy (catalog
250, the slot just before this one), Jumping Mary, Herculean Guy, Rally, GT Racing and Japanese
Sumo.

Code entry points *(code, bank 1)*: case 251 of the program's main switch, at 0x0C3DA9, calls
**`forestadventure_main` (0x0CB9BB)**, then the frame wait with argument 1 (call at 0x0C3DB5).

## Gameplay

*(observed)*

- "STAGE 1". HUD: **LIFE 3** with three red hearts at top left, **SCORE 0000** at top right.
- The hero starts at the left end of a grassy rock ledge above a deep jungle. Two flowers (a red
  one and a yellow one) grow on the ledge; a wooden crate and an orange round creature (a pumpkin
  face) were seen at the right edge.
- Left/Right walk; A jumps. While the hero is in the air the view scrolls up and down with him.
  The screen did not scroll sideways in the runs (the hero never went far from the left end,
  because the script walked right and left by the same amounts).
- No enemy contact, item pick-up or score change happened in 3 000 frames; LIFE stayed 3.
- With no input the hero just stood at the start.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed)* |
| B | a swinging pose was seen once; perhaps an attack *(inferred)* |
| Up / Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

STAGE 1 → play *(observed)*. The end of a stage, death and game over were not reached.

## Graphics

*(observed)* A detailed rain-forest backdrop (tall trees, waterfalls of foliage, ferns in the
foreground), floating grass-topped rock ledges, and a large hero sprite. Gold HUD lettering with
green digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 135–175 sample starts per 500 frames during play. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 66–100
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.

## Open questions

- Stage layout and length, enemies, what the flowers are (items?), and what B does.
