# Earth Shaker

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 428 |
| Program ID | 0x51 |
| Flash bank | 5 |
| Menu path | Mini Game → ACTION, entry 29 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 428` |

A top-down action game: a round ninja head with a sword stands on a tiled floor while beetles
crawl in from the edges; he leaps up and slams down to crush them with a shock wave *(observed)*.

Program 0x51 is shared with 9 other games: Air Defense, [Balance Ball](421-balance-ball.md), [Balloon Archer](422-balloon-archer.md), Bubble Shooter, Button Jumper, Colorful Box, [Dudu Rush](426-dudu-rush.md), Earn Stars, Cylinders. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 428 at 0x08FC21 calls **`earthshaker_main` (0x06A2DC)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 528 at 0x08FC2F runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: three ninja-head icons (lives) at the top left and the score at the top right.
- The floor is a grid of teal stone slabs inside a riveted metal frame, lit from the centre.
  Beetles in purple, orange, green and red walk in from all sides; more colours appear as time
  goes on.
- Holding A grows a white circle under the ninja. On release he jumps up (a black shadow stays on
  the floor) and lands a moment later with a yellow shock-wave arc. Beetles inside the wave puff
  away and each one shows "10"; the score rises by 10 per beetle.
- The score was 110 by frame 2600 in the generic run, and one life icon had gone by frame 2100
  (beetle contact, *inferred*). No game over was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A held to get ready, released to attack, and describes
jumping high and crashing down so that the shock wave and the blade wipe out the beetles, while
keeping clear of them.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ninja *(observed)* |
| A (hold) | charge: a white circle grows under the ninja *(observed)* |
| A (release) | leap and slam, shock wave kills nearby beetles *(observed: released at frame 340, landed at about 396, +20)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No level or game-over screen was reached.

## Graphics

*(observed)* A dim teal tiled arena with a vignette, small bright beetle sprites, a large ninja
sprite that grows as it rises, white puff and yellow arc effects, small "10" score pop-ups.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 101–127 sample starts per 300 frames throughout. Most started
waves: 0x1AA5D2, 0x1C8EA2 (each about 295 times in 2 700 frames).

## Unused content

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists about 3 100 words of unreached code in bank 5: six routines at 0x068BD9–0x069434 (random numbers, effect 90, sprite drawing, one of 1 248 words) and, by address, more at 0x06A6AD–0x06BB22 and 0x06D148 *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every second frame (wait argument 2).
- The size of the white circle while A is held probably sets the reach of the shock wave
  *(inferred, not measured)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `earthshaker_main` | 0x06A2DC | per-frame handler |
| `earthshaker_init` | 0x0688EA | on entry: video, RAM clear, set-up (sub_068856, sub_06972A, sub_068F43), music |
| `earthshaker_read_input` | 0x068A38 | D-pad and A (25 reads) into [0x160C]–[0x1611]; B is not read |
| [0x160C]–[0x1611] | RAM | key words |

## Open questions

- Does a longer charge give a wider wave? What costs a life exactly?
