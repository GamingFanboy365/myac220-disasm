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
its tip, next to a black hole. A press of A on a pole extends it and pushes the ball; the ball
must end in the hole, and **MOVES** counts the presses *(observed: level 1 solved with one press;
code, see Rules)*. Program 0x52 also runs [Funny Face](433-funny-face.md),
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
- A on and near the pole changed nothing and MOVES stayed 00 in the first runs: the arrow was not
  exactly on the pole. With the arrow moved onto the pole it turns into a pointing hand; one A
  press (6 frames) then set MOVES to 01, the pole slid out section by section, pushed the ball
  into the hole, and **Level Completed!** appeared, followed by LEVEL 02 with a new layout
  *(observed, frames 200–600)*.
- B restarted the level (the screen dimmed and came back).

### Rules

*(code, bank 5)*

- **15 levels** ([0x1601] 1–15); each level has its own number of poles (count at 0x1606 + level,
  pole records of 5 words from 0x1621) (`telescopepole_load_level` 0x06F046).
- For each pole with the arrow on it (`telescopepole_arrow_on_pole` 0x06264C), A runs
  `telescopepole_count_move` (0x0629B4): on a press (key state held or new) with the latch
  [0x1604] clear and MOVES below 99, the latch is set and **MOVES** [0x1616] goes up by 1, unless
  the ball is still moving. Then sfx 0x55 and `telescopepole_extend_pole` (0x0629F6) push the pole
  out and start the ball. Releasing A clears the latch, so each press counts once
  (`telescopepole_pole_input` 0x0625A6).
- The ball moves every fifth frame and stops at poles and at the frame (`telescopepole_update`
  0x0631E3): it is blocked when an active record other than kinds 0, 0xD and 0xE sits in the
  next cell in its direction (`telescopepole_ball_blocked` 0x064575) *(code, tenth pass)*. The
  board objects are 5-word records from 0x1621 (+0 column, +1 row, +2 kind); [0x161B] holds the
  record index of the hole and [0x161C] that of the ball. When the two records have the same
  column and row (`telescopepole_ball_in_hole` 0x0646E2) the ball sinks (sfx 8 every
  10 frames) and message sprite 0x61 is shown (0x5F after level 15) for 30 frames; then the next
  level, or the exit (catalog + 100) after level 15 (`telescopepole_level_clear` 0x06472B).
- B restarts the screen ([0x1600] = −1).
- There is a level-select screen (mode [0x1603] = 1, `telescopepole_level_select` 0x06EF1C: Up/Down
  change the level 1–15, wrapping, once per press; A starts play), but no code sets the mode to 1:
  `telescopepole_init` stores 0 (0x06EECE) and the select screen stores 0 (0x06EFD2). So the game
  always starts at level 1 *(code; observed: play starts at once)*. With `MYAC_POKE="1603=1@3"`
  the select screen appears; two Up presses went 01 → 15 → 14 and A started level 14
  *(observed)*. See [Games: unused content](../unused-content-games.md).

## Controls

| Button | Action |
|--------|--------|
| D-pad (held) | move the arrow (`telescopepole_move_arrow` 0x06481B) *(observed)* |
| A | with the arrow on a pole: extend it (one move) *(observed, code)* |
| B | restart the level *(observed)*; the handler itself reads B (key code 7) *(code, `telescopepole_main` 0x06EED3)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once → Level Completed! → next level *(observed)*; after level 15 the exit *(code)*.

## Graphics

*(observed)* A billiard-table look: felt with grid lines, polished wood rails, metal corner caps;
neon-outlined HUD panels with blue and orange letters.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 19–23 sample starts per 300 frames, 10
distinct waves: a sparse tune running throughout; none while the pause box was up.

## Unused content

A level-select screen that nothing opens (see Rules) *(code, observed with a RAM poke)*. The
dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) found
nothing else.

## Notes for ports

- 2-frame wait *(code)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `telescopepole_main` | 0x06EED3 | per-frame handler |
| `telescopepole_init` | 0x06EDFF | on entry: 7 palette sets, TEXT map, start values 0x1600–0x1615 |
| `telescopepole_level_select` | 0x06EF1C | mode 1: level select (not reached, see Rules) |
| `telescopepole_play` | 0x06FF82 | play frame: load, board, update, clear, HUD, arrow |
| `telescopepole_draw_board` | 0x06FB86 | poles, ball and hole; calls the pole input |
| `telescopepole_pole_input` | 0x0625A6 | A on a pole: count the move, extend the pole |
| `telescopepole_count_move` | 0x0629B4 | MOVES + 1 once per press, up to 99 |
| `telescopepole_extend_pole` | 0x0629F6 | pushes the pole out, starts the ball |
| `telescopepole_update` | 0x0631E3 | every fifth frame: moves the ball |
| `telescopepole_ball_in_hole` | 0x0646E2 | ball on the hole test |
| `telescopepole_level_clear` | 0x06472B | the ball sinks, message, next level or exit |
| `telescopepole_draw_hud` | 0x06FEDE | LEVEL and MOVES panels |
| [0x1601] | RAM | level 1–15 |
| [0x1603] | RAM | mode: 1 level select, else play |
| [0x1616] | RAM | MOVES |
| [0x161F] / [0x1620] | RAM | arrow position |
| `telescopepole_ball_blocked` | 0x064575 | the ball stops before an active record in its path |
| [0x161B] / [0x161C] | RAM | record index of the hole / of the ball (not positions; corrected in the tenth pass) *(code; observed on level 1: 5 and 6, unchanged every frame; record 5 at column 6, row 4, kind 0; record 6, the ball, at column 3, row 4, kind 0xD, to the left of the hole as on screen)* |
| 0x1621 + 5 × n | RAM | board records: column, row, kind, … |

## Open questions

- Whether a pole can only extend in the one direction it points, and whether it ever retracts.
  (Answered: A with the arrow on the pole extends it, and each A press counts one move.)
