# Elvish Boy

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 250 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 17 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 250` |

A side-scrolling platform game: a red-haired boy in green runs and jumps across tall chequered
pillars by the sea, shooting at birds *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), Pair Match, [Jumping Mary](044-jumping-mary.md), Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, Forest Adventure, [Japanese Sumo](260-japanese-sumo.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 250 at 0x0C3D90 calls **`elvishboy_main` (0x0CB8C7)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 350 at 0x0C3DA1 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LIFE 3** with three hearts at the top left and **SCORE 0000** at the top right.
- The ground is a row of tall pink-and-blue chequered pillars with gaps between them, decorated
  with sunflowers and red flowers; a city skyline and the sea lie behind. The view scrolls right
  as the boy advances.
- Dark birds swoop in; a yellow spinning star sits on one pillar; a coin was seen floating.
- A heart was lost at about frame 2200 and LIFE went from 3 to 2 at about frame 2350, after
  which the hearts were full again: hearts are hit points within one life *(inferred)*.
- The score stayed at 0; no level end was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to jump and B to shoot.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed: the boy was in the air during the A presses)* |
| B | shoot: a small blue ring flies forward *(observed at frames 1600 and 1700)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*.

## Graphics

*(observed)* Bright blue sky with large white clouds, chequered pillars, a far-off city and
sea; small sprites with dark outlines.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 95–112 sample starts per 300 frames throughout. Wave
0x1C18EF started most often (291 times).

## Unused content

None found; not searched.

## Notes for ports

- Logic every frame (wait argument 1). The `main` case sets all three commit flags.

## Open questions

- What scores points (birds shot, coins)? How long is a level?
