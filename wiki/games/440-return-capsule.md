# Return Capsule (RETURN CAPSULE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 440 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 34 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 440` |

A sliding puzzle in space: a capsule glides in the pressed direction until it hits a block, and it
must come to rest on a green landing pad; sliding past every block sends it off the screen and
the level restarts *(observed: sliding, stopping at a block, loss off-screen; inferred: the pad
is the goal)*. Program 0x52 also runs [Funny Face](433-funny-face.md),
[Happy Smile](434-happy-smile.md), [Pass Maze Road](437-pass-maze-road.md),
[Telescope Pole](441-telescope-pole.md), [Fly Through Flowers](431-fly-through-flowers.md),
[Full Moon Night](432-full-moon-night.md), [Monkey Brothers](436-monkey-brothers.md),
[Icecream](435-icecream.md), [Fish Killer](430-fish-killer.md), [Pinball](438-pinball.md),
[Polar Bear](439-polar-bear.md) and [Color Stone Loops](442-color-stone-loops.md).

Code entry points *(code, bank 5)*:

- `main` case 440 at 0x08FD2F calls **`returncapsule_main` (0x0889F5)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FD38).
- The twin case 540 at 0x08FD3D reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.

## Gameplay

*(observed)*

- "LEVEL 01" and then "GAME START!" over a starfield. HUD: **LEVEL 01** at top left and a small
  clock at bottom right counting up from **00:00** at about real time.
- Level 1: a ring of grey studded blocks, the blue round capsule (with a little face) in the
  middle, and a green square pad at the left.
- Down sent the capsule sliding down and off the bottom edge; the screen faded and the level
  restarted (clock back to 00:00). Up slid it until it stopped under the top block. Left from
  there slid it off the left edge.
- B restarted the level ("LEVEL 01" banner).

## Controls

| Button | Action |
|--------|--------|
| D-pad | slide the capsule until it hits a block *(observed)* |
| B | restart the level *(observed)* |
| A | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL nn → GAME START! → play → (lost) restart *(observed)*. Landing on the pad was not
achieved.

## Graphics

*(observed)* A starfield with small nebula glows, bevelled metal blocks with a star stud, a
glowing cyan capsule, a green pad; chrome-style HUD letters. While the pause box is open the
clock shows **88:88** in dim digits: probably the unlit "segment" background of the clock with
the digit sprites hidden *(observed; cause inferred)*.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* almost silent: 3 sample starts in 2 400
frames (frames 754, 1 602 and 2 100, i.e. at a loss, a restart and the pause box), no music. A
static call-graph search of bank 5 finds no path from `returncapsule_main` to `sound_play_music`
(0x08CBF2) *(code; indirect calls not followed)*, so the missing music is probably by design
*(inferred)*.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. No background music *(observed)*.

### Code map

*(code, bank 5)* Only the routines below are named so far; the game logic itself is not yet mapped.

| Routine or RAM | Address | Role |
|---|---|---|
| `returncapsule_main` | 0x0889F5 | per-frame handler |
| `returncapsule_init` | 0x088915 | on entry: 13 palette sets, TEXT map, sprite clear, start values 0x1601–0x1628 |

## Open questions

- Whether landing on the pad is enough or the capsule must also be stopped there by a block; how
  many levels.
