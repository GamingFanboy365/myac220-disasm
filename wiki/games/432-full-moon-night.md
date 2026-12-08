# Full Moon Night

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 432 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → ACTION, entry 31 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 432` |

A single-screen platform puzzle at night: a grey werewolf starts at the bottom of a misty valley
below a dark castle; a golden key and a wooden door are on the top ledge, and a green zombie
guards a blue potion on a ledge at the right *(observed)*.

Program 0x52 is shared with 12 other games: Fish Killer, [Fly Through Flowers](431-fly-through-flowers.md), Funny Face, Happy Smile, Icecream, [Monkey Brothers](436-monkey-brothers.md), Pass Maze Road, Pinball, Polar Bear, Return Capsule, Telescope Pole, Color Stone Loops. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 432 at 0x08FC7C calls **`fullmoonnight_main` (0x07539D)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 532 at 0x08FC8A runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: only **Level 1** at the top left.
- The screen is framed by earth and grass. Three grassy ledges rise like steps from the bottom
  left to the right, with a separate top-left ledge holding the door and the key. The key turns
  and glints. The zombie shuffles back and forth beside the potion.
- The werewolf jumped and moved about the lower ledges in the scripted runs; the key was not
  reached and the zombie was not met, so the effect of the potion and of touching the zombie were
  not seen.
- The aim is probably to take the key to the door *(inferred from the layout)*.

No description of this title was found in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for the other Mini
Game articles.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed: A at frame 200, airborne at frames 210–240)* |
| B, Up | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*.

## Graphics

*(observed)* A painted night scene: a pale moonlit sky, fog, a black castle with spires on a
crag, mossy earth ledges; detailed sprites for the werewolf and the zombie.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sparse: 17–34 sample starts per 300 frames for the whole
run. Most started waves: 0x1B6CC6, 0x1AF118, 0x1A873A.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `fullmoonnight_main` | 0x07539D | per-frame handler |
| `fullmoonnight_init` | 0x07540A | on entry: system_init, RAM clear, sub_0754B1, 12 palette sets |
| `fullmoonnight_clear_unused_sprites` | 0x07566C | frees sprite slots used last frame but not this one |
| `fullmoonnight_do_pending_fade` | 0x0754DB | fade request [0x168E]: 0x5A in, 0x5B out |
| [0x1600] / [0x1601] | RAM | sprite slots used last frame / this frame |
| [0x168E] | RAM | fade request |

## Open questions

- What does the potion do (a transformation, given the title and the werewolf)?
- Is the zombie deadly or can it be defeated?
