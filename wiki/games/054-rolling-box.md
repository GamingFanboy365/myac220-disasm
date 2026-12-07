# Rolling Box (ROLLING BOX)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 54 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → PUZZLE, entry 8 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 54` |

A block-rolling puzzle: a tall wooden block (one tile by one tile by two tiles) is tipped over
and over across a floating platform until it drops upright into a square hole *(observed: level
1 solved)*. This is the game of Bloxorz, a 2007 Flash game by Damien Clarke in which a 1 × 1 × 2
block is rolled across tiles and must fall upright through a square hole (checked with a web
search: [Flash Gaming Wiki, "Bloxorz"](https://flashgaming.fandom.com/wiki/Bloxorz)); the level 1
layout here looks much like Bloxorz's first stage, but no link between the two was checked. See
also [Silversphere](272-silversphere.md). Program 0x21 also runs
[Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Hare Fighter](033-hare-fighter.md),
[Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md),
[Homeward Journey](031-homeward-journey.md), [Minibee](053-minibee.md),
[Cartoon Match](055-cartoon-match.md) and other Mini Games.

Code entry points *(code, bank 2)*:

- `main` case 54 at 0x08027C calls **`rollingbox_main` (0x07D12C)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x080285).
- The twin case 154 at 0x08028A reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 01" banner over an orange tiled platform floating in a blue sky with clouds; a dark
  square hole near the right end. HUD: **LEVEL 01** and **MOVE 0000**.
- Each D-pad press tips the block one way; each roll adds 1 to MOVE. Standing, it falls flat over
  two tiles; lying, it rolls sideways or stands up again.
- Rolling off the edge: the block tumbles out of view, the screen darkens, and the level starts
  again with "LEVEL 01" and MOVE 0000.
- Level 1 was solved with the presses Right, Right, Down, Right, Right, Down, Up, Right, Down
  (45 frames apart): the block dropped into the hole and **LEVEL 02** began. Level 2 has three
  separate square platforms, one with a hole and the middle one with a tile marked with an X
  (a switch? *(inferred)*). MOVE showed **0009** on level 2: the count carries over between
  levels.

## Controls

| Button | Action |
|--------|--------|
| D-pad | tip/roll the block one step *(observed)* |
| A, B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL nn banner → play → (fall: restart) / (hole: next level) *(observed for level 1 → 2)*.

## Graphics

*(observed)* A photo-like sky background, isometric orange tiles with darker edges, a
wood-grain block with shading; rounded pastel-coloured HUD letters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 76–99 sample starts per 300 frames, 23
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*. Inputs during a roll animation (about 30 frames) were not tested; the
  scripts used 45-frame gaps.

## Open questions

- What the X tile on level 2 does; how many levels there are; whether MOVE is a score or just a
  counter.
- Repro of the level 1 clear: `-i C:0x100:250:256 -i C:0x100:295:301 -i C:0x40:340:346 -i
  C:0x100:385:391 -i C:0x100:430:436 -i C:0x40:475:481 -i C:0x20:520:526 -i C:0x100:565:571 -i
  C:0x40:610:616` with `-c 54 -f 1300`.
