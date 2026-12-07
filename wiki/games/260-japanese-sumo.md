# Japanese Sumo

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 260 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 14 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 260` |

A one-on-one sumo bout against the computer on a round ring, with a referee between the two
wrestlers, best of three rounds *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), Pair Match, [Jumping Mary](044-jumping-mary.md), Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, [Elvish Boy](250-elvish-boy.md), [Forest Adventure](251-forest-adventure.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 260 at 0x0C3DC2 calls **`japanesesumo_main` (0x09EB02)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 360 at 0x0C3DD3 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **CHOOSE PLAYER**: five portraits with names, **AXELA**, **BALZE** and **MAXN** in the top row,
  **ZEN** and **ZAM** below. A green frame marks the choice; AXELA was chosen with A.
- "STAGE 1", then "GO!". HUD: **1P** with three round markers and a long blue strength bar at the
  top left, **VS** in the middle, the computer's bar and markers with **COM** at the top right.
- The two wrestlers start at the sides of a round patterned ring in a wooden hall with red
  curtains; the referee in a purple robe holds up a fan.
- The wrestlers close in and grapple. In the generic run the player lost all three rounds ("YOU
  LOSE!" at about frames 800, 1900 and 2500, with "ROUND 2" and "ROUND 3" between); after a
  loss the winner raises his arms and the loser is pushed out of the ring. A COM round marker
  turned blue after each COM win.
- What follows three lost rounds was not seen (play was still on the result at frame 2600).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move, A to attack and B to wrestle, and says there are opponents of
three difficulty levels with a tip before each bout.

## Controls

| Button | Action |
|--------|--------|
| D-pad (CHOOSE PLAYER) | move the frame *(inferred)* |
| A | choose *(observed)*; attack in the bout *(from the Denver overview)* |
| Left / Right | move *(from the Denver overview; not isolated)* |
| B | grapple *(from the Denver overview; not isolated)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

CHOOSE PLAYER → STAGE 1 → GO! → round → YOU LOSE! → ROUND 2 … *(observed)*. A won round and stage
2 were not reached.

## Graphics

*(observed)* Detailed painted portraits on the selection screen; large wrestler sprites; a dark
wooden hall with red drapes and a ring with concentric rings of colour.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 260 -f 2700`)* 75–88 sample starts per 300 frames over
the whole run (86, 81, 84, 75, 86, 88, 85, 88, 86; the run ended on the CHOOSE PLAYER screen). An
earlier emulator build lost the music when a song looped, at about frame 1800 here; that is fixed
([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1BFBED, 0x1E0A4F, 0x1BDF35.

## Unused content

None found. Whether the five wrestlers differ in strength was not checked.

## Notes for ports

- Logic every frame (wait argument 1); the `main` case sets all three commit flags.

## Open questions

- How are bouts won (pushing the other out, the strength bar)?
- How many stages, and is the opponent always the same wrestler?
