# Mad Ball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 289 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 25 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 289` |

A side-view puzzle platformer in a dark dungeon: a red ball with eyes rolls and jumps along stone
ledges collecting gold coins *(observed)*.

Program 0x32 is shared with 7 other games: [Ice Hockey](029-ice-hockey.md), [Curling](030-curling.md), [Jumping Ball](288-jumping-ball.md), [Glide Object](291-glide-object.md), [City Battle](292-city-battle.md), Tower Defense, [Submarine](294-submarine.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 289 at 0x0B3CFF calls **`madball_main` (0x0A521C)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 389 at 0x0B3D0D runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD at the bottom: **STAGE 1**, a coin icon with **0/2**, and **SCORE 0000**.
- The view follows the ball through olive-green brick corridors with wall torches, a wooden
  arrow signpost at the start, and a tall yellow block (a door or goal, *inferred*).
- Each coin shows "+10" and adds 10 points; the counter goes to 1/2.
- The ball can be destroyed: it shattered at about frame 2100 and burst in a red splash at frame
  2400. It then restarts at the signpost with **0/2** and **SCORE 0000** again, so the stage
  restarts from scratch.
- Neither coin pair was completed and no exit was reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, says the ball bursts in dangerous areas, and that every golden
object must be collected before the stage can be passed.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | roll *(observed)* |
| A or Up | jump *(inferred; the ball was in the air during the generic run's A presses, not isolated)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once; restart after the ball bursts *(observed)*.

## Graphics

*(observed)* Dim brick walls in olive tones, thin stone ledges, flickering torches; the ball is a
glossy red sprite with big eyes; red splash and shard animations when it bursts.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 66–78 sample starts per 300 frames throughout. Most started
waves: 0x1D13D0, 0x1ABD76, 0x1AF5A2.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- Score and coin count reset when the ball bursts.

### Code map

*(code, bank 3)* `madball_main` (0x0A521C) is the per-frame handler; `madball_init` (0x0A52B6)
runs on entry (music 0x11); `madball_draw_sprite_pair` (0x091850) is its drawing wrapper. Game
routines have not been named.

## Open questions

- What destroys the ball (spikes, a fall height, the torches)?
- What is the yellow block?
