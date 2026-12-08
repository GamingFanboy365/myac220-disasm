# Bumper Balls (BUMPER BALLS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 66 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → TABLE, entry 10 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 66` |

A flicking game on an octagonal table: the player (pink balls, "human") and the computer (blue balls,
"cpu") each line up their balls on one side and knock the other side's balls off the table *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), [30 Degree](057-30-degree.md), [Cups Changing](058-cups-changing.md), [PaoPao](059-paopao.md), [West Cowboy](061-west-cowboy.md), [Big Shot Checker](064-big-shot-checker.md), [Happy Night](065-happy-night.md), [Sea Fight](067-sea-fight.md), [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), [Pocket Change](080-pocket-change.md), [Polar Slot Machine](081-polar-slot-machine.md), [Brain Challenge](082-brain-challenge.md), [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 66 at 0x0C3B8D calls **`bumperballs_main` (0x0C7154)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 166 at 0x0C3B9B runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1", "ROUND 1". HUD at the right: a sun badge with the stage number and **ROUND 1**, a **CPU**
  card and a **HUMAN** card, each with three stars.
- A row of blue balls stands along the top of the table and a row of pink balls along the bottom.
- A white hand pointer moves slowly with the D-pad. With it on a pink ball, A selects the ball: a bracket
  appears and a dotted aim line swings back and forth. Holding A fills a power bar under the ball; on
  release the ball shoots along the aim line. One shot knocked two blue balls off the top of the table.
- Whether and when the computer takes its turn was not seen in 1 700 frames.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A held to get ready, released to hit; the aim is to knock all
  the other side's balls out.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the pointer *(observed)* |
| A | select a ball; hold for power, release to shoot *(observed)* |
| B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

STAGE 1 → ROUND 1 → play *(observed)*. Round end was not reached; the three stars per side probably count rounds won *(inferred)*.

## Graphics

*(observed)* A table made of pastel jigsaw pieces in an octagonal green frame, on a sunny meadow; glossy balls with a swirl.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 66 -f 2400`, no input)* Sample starts per 300 frames: 85, 83, 87, 103, 109, 95, 92, 82;
27 distinct waves; most started: 0x1E7AFF, 0x1E0A4F, 0x1B5C93. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 1)* `bumperballs_main` (0x0C7154) is the per-frame handler; `bumperballs_init`
(0x0C6E48) runs on entry (calls the set-up routine 0x0B4A6A). No game routines have been named
yet.

## Open questions

- Does the computer move, and how long does it take?
- What the stars count.
