# Telescope Pole (TELESCOPE POLE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 441 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 35 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 441` |

A table puzzle: on a green felt board a collapsed telescopic metal pole lies with a silver ball at
its tip, next to a black hole; a **MOVES** counter suggests the pole is extended or turned in a
limited number of moves to push the ball into the hole *(observed: layout and HUD; inferred: the
rules — the pole never moved in the runs)*. Program 0x52 also runs [Funny Face](433-funny-face.md),
[Happy Smile](434-happy-smile.md), [Pass Maze Road](437-pass-maze-road.md),
[Return Capsule](440-return-capsule.md), [Fly Through Flowers](431-fly-through-flowers.md),
[Full Moon Night](432-full-moon-night.md), [Monkey Brothers](436-monkey-brothers.md),
[Icecream](435-icecream.md), [Fish Killer](430-fish-killer.md), [Pinball](438-pinball.md),
[Polar Bear](439-polar-bear.md) and [Color Stone Loops](442-color-stone-loops.md).

Code entry points *(code, bank 5)*:

- `main` case 441 at 0x08FD45 calls **`telescopepole_main` (0x06EED3)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FD4E).
- The twin case 541 at 0x08FD53 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.
- `telescopepole_main` calls `sound_play_music` (0x08CBF2) directly, at 0x06EEE6 *(code)*.

## Gameplay

*(observed)*

- Board: a green felt surface with a faint grid in a wooden frame with dark corner pockets, on a
  wooden table. HUD panels at the right: **LEVEL 01** and **MOVES 00**.
- Level 1: the pole (grey sections, collapsed) points right from the left side of the board, a
  silver ball at its tip, and a black hole a short way to the right.
- A white arrow cursor moves over the board. Short (6-frame) D-pad presses did not move it; held
  presses (about 45 frames) did, a little at a time.
- A on and near the pole changed nothing and MOVES stayed 00. B restarted the level (the screen
  dimmed and came back).

## Controls

| Button | Action |
|--------|--------|
| D-pad (held) | move the cursor *(observed)* |
| A | no visible effect in the runs *(observed)* |
| B | restart the level *(observed)*; the handler itself reads B (key code 7) *(code, `telescopepole_main` 0x06EED3)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No move, solved level or later level was seen.

## Graphics

*(observed)* A billiard-table look: felt with grid lines, polished wood rails, metal corner caps;
neon-outlined HUD panels with blue and orange letters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 19–23 sample starts per 300 frames, 10
distinct waves: a sparse tune running throughout; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 5)* Only two routines are named so far.

| Routine or RAM | Address | Role |
|---|---|---|
| `telescopepole_main` | 0x06EED3 | per-frame handler |
| `telescopepole_init` | 0x06EDFF | on entry: 7 palette sets, TEXT map, start values 0x1600–0x1615 |

## Open questions

- How the pole is operated (select its base, then a direction to extend?); what counts as a
  move.
