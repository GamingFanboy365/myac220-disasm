# Panda Labyrinth (PANDA LABYRINTH)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 230 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → PUZZLE, entry 19 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 230` |

A box-pushing puzzle on floating isometric walkways: a panda pushes wooden crates, and level 1
has two crates and two magenta-topped tiles, so the aim is probably to push each crate onto a
magenta tile *(observed: pushing; inferred: the goal)*. That is the scheme of Sokoban (checked
with a web search: [Wikipedia, "Sokoban"](https://en.wikipedia.org/wiki/Sokoban)); see also
[Move Box](014-move-box.md). Program 0x41 also runs [Super Brick](223-super-brick.md),
[Seize Jewelry](222-seize-jewelry.md), [Greedy Girl](229-greedy-girl.md),
[Good Fisherman](218-good-fisherman.md), [Open Gold Box](221-open-gold-box.md),
[Gas Station](226-gas-station.md), [Cake Store](232-cake-store.md),
[Motocross](220-motocross.md), [Dodgeball](228-dodgeball.md),
[Beach Volleyball](231-beach-volleyball.md), [Cake Party](215-cake-party.md),
[Super Porter](225-super-porter.md) and other games.

Code entry points *(code, bank 4)*:

- `main` case 230 at 0x08E491 calls **`pandalabyrinth_main` (0x020000)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08E49A).
- The twin case 330 at 0x08E49F reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 01" banner and a **LEVEL 01** title bar at the top; **TIME 00:00** at bottom right
  counting up at about real time.
- The walkways are pale-green cubes floating over a dark spiral. On level 1: the panda starts on
  a light-blue tile, two wooden crates stand nearby, two cubes have magenta tops, and at the top
  right a stack of white panels and an orange cube mark the far end (exit? *(inferred)*).
- Each D-pad press moves the panda one cube; walking into a crate pushes it one cube.
- B restarted the level ("LEVEL 01" banner, TIME back to 00:00).

## Controls

| Button | Action |
|--------|--------|
| D-pad | walk / push a crate *(observed)* |
| B | restart the level *(observed)* |
| A | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL nn → play *(observed)*. Solving the level was not achieved.

## Graphics

*(observed)* Pre-rendered-looking 3D cubes with soft shading, a panda sprite, a metallic title
bar with orange outlined digits, a small blue timer box.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 98–119 sample starts per 300 frames, 14
distinct waves; none while the pause box was up.

## Unused content

None found; not searched.

## Notes for ports

- 2-frame wait *(code)*. The diagonal isometric view means each D-pad direction maps to one grid
  axis; which screen diagonal each button takes was not written down.

## Open questions

- Whether crates on the magenta tiles open the exit at top right; whether there is an undo.
