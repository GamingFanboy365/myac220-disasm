# Fly Through Flowers

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 431 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → ACTION, entry 30 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 431` |

A flying game at night: a small propeller creature takes off from a red flower pad and flies
through a row of pink flowers hanging in the sky, picking them off one by one *(observed)*.

Program 0x52 is shared with 12 other games: Fish Killer, [Full Moon Night](432-full-moon-night.md), Funny Face, Happy Smile, Icecream, [Monkey Brothers](436-monkey-brothers.md), Pass Maze Road, Pinball, Polar Bear, Return Capsule, Telescope Pole, Color Stone Loops. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 431 at 0x08FC66 calls **`flythroughflowers_main` (0x04D0EC)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 531 at 0x08FC74 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "Start", with a purple speech bubble over the pad. A row of eleven pink flowers floats across
  the upper middle of the screen; a crescent moon and a dark town skyline are at the bottom.
- HUD panel at the bottom left: a score **00000**, a rainbow-coloured bar, the creature's icon
  with **5** (lives, *inferred*), and a counter with a small "|||" icon starting at **03**.
- Holding Up made the creature climb from the pad; it passed through the flower row, one flower
  vanished with a "+10" pop-up and the score became 00010.
- Each press of A took one from the counter (03 → 02 at frame 204, 02 → 01 at frame 372); what A
  sets off on screen was not seen clearly (a small white spark near the creature).
- The flight back to the pad, the end of a round and the use of the rainbow bar were not seen.

No description of this title was found in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for the other Mini
Game articles.

## Controls

| Button | Action |
|--------|--------|
| Up | climb *(observed)* |
| Left / Right | fly sideways *(observed: the creature drifted left during Left)* |
| A | uses one unit of the counter *(observed)*; effect not determined |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Start → play *(observed)*.

## Graphics

*(observed)* A dark blue night sky with faint stars, pink five-petalled flowers, a red flower pad,
a crescent moon, a translucent rounded HUD panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 431 -f 2700`)* 82–109 sample starts per 300 frames over
the whole run (84, 83, 87, 103, 109, 95, 92, 82, 88). These are the same counts as
[Crossing](084-crossing.md), with the same start pattern but other wave addresses (most started:
0x1C7680, 0x1C1CDC, 0x1B53BA), so it looks like the same tune stored again *(inferred)*. An
earlier emulator build lost the music when the song looped, at about frame 1800; that is fixed
([docs/spu.md](../../docs/spu.md) §7).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `flythroughflowers_main` | 0x04D0EC | per-frame handler |
| `flythroughflowers_init` | 0x04CC9D | on entry: resources, system_init, start values of 0x1600, 0x1601 and 0x1617 |

## Open questions

- What does A do, and what refills the counter?
- What is the rainbow bar (fuel or time)? Does the round end when all flowers are gone?
