# Robot War

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 56 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 3 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 56` |

A top-down tank battle in a closed metal arena: the player's white tank fights green enemy tanks
that enter from the edges *(observed)*.

Program 0x12 is shared with 14 other games: 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, [West Cowboy](061-west-cowboy.md), Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge, [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 56 at 0x0C3ADA calls **`robotwar_main` (0x03D98B)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 156 at 0x0C3AE8 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1" is shown over the arena. HUD: **STAGE** with a small bar at the top left, **SCORE
  0000** in the middle, **LIFE 3** at the top right.
- The arena is a blue tiled floor with dark walls, two grey blocks and a pair of cyan pads near
  the middle. Enemy tanks enter from gates in the walls and fire orange shells.
- Each enemy tank destroyed gave **5** points (0005, 0010, 0015 in the generic run).
- When the player's tank is hit it explodes and a new one appears at the bottom gate; LIFE goes
  down by one. LIFE reached 0 at about frame 2100 and play still went on to frame 2700, so the
  game-over condition was not seen.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad as moving the tank and A as shooting, and the aim as defeating every
soldier or boss of each level.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the tank; it turns to face the direction pressed *(observed: Up, then Right)* |
| A | fire in the facing direction *(observed: A at frame 420 fired right and destroyed a tank, +5)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

STAGE 1 → play *(observed)*. No stage-clear or game-over screen was reached.

## Graphics

*(observed)* A dark steel frame round a blue grid floor lit from the top left; small tank sprites
in eight facings; orange shells, small and large explosions.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 56 -f 2700`, no input)* 107–126 sample starts per 300
frames to frame 2100, then 90 and 85: no drop. In this run LIFE was 0 by frame 1800, **GAME OVER**
showed at about frame 2000 and the game went back to the main menu by frame 2200, so the last
windows are mostly the menu music. An earlier emulator build lost the music when a song looped
(6–8 starts per 300 frames from frame 2100 in that run); that was the emulator, not the game, and
is fixed ([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1C6F3F, 0x1C503F, 0x1E8E5F.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).

## Open questions

- What happens at LIFE 0 (in a no-input run: GAME OVER, then the main menu; see Sound), and how
  many tanks make up a stage?
- Do the cyan pads or grey blocks do anything (cover, power-ups)?
