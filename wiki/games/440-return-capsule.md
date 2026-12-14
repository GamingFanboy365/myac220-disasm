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
the level restarts *(observed: sliding, stopping at a block, loss off-screen; code: the pad is
the goal, see Rules)*. Program 0x52 also runs [Funny Face](433-funny-face.md),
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

### Rules

*(code, bank 5)*

- **18 levels** ([0x1601] 1–18), read from the level tables with `far_read`
  (`returncapsule_load_level` 0x088B0A).
- The level is cleared ([0x160A] = 1) when the capsule stands on the goal pad, or when no object
  of kind 4 is left (`returncapsule_check_clear` 0x072622; the role of kind 4 is *inferred* to be
  a second goal type, not seen on screen).
- **Objects** *(ninth pass)*: the board has the capsule, the goal pad, two kinds of block,
  numbered blocks (sprite 0x20 with a digit) and a pair of warps (`returncapsule_draw_board`
  0x088DBF).
  - A numbered block, once set off, counts down from 6, one step every 15 frames, then bursts (sfx
    0x1B) and is gone (`returncapsule_count_down_block` 0x072515,
    `returncapsule_draw_block_burst` 0x0726D4). The naming pass saw pink blocks showing 6 on level
    12 *(observed)*. What sets one off was not followed.
  - The goal pad starts animating once no kind-4 object is left (`returncapsule_animate_goal`
    0x0724C6, started from `returncapsule_draw_board`). The naming pass reads kind 4 as the
    numbered blocks, so the pad would come alive once they have all burst *(code; the kind-4 =
    numbered block match is the naming pass's)*.
  - Stepping on one warp moves the capsule to the other, both ways, while both are active
    (`returncapsule_check_warp` 0x072783, after each step of `returncapsule_control`).
  - Some blocks turn the sliding capsule by a right angle, depending on their orientation (sfx
    0x54) (`returncapsule_deflect` 0x072988).
- The clock counts 30 ticks a second (`returncapsule_tick_clock` 0x072A29); at the 2-frame wait
  that is real time, as observed.
- On a clear the message sprite 0x4C is shown (0x4D after the last level), sfx 0x14 plays at frame
  30 and the next level starts at frame 60; after level 18 the game exits (catalog + 100). A lost
  capsule restarts the level, and B restarts it at any time (`returncapsule_play` 0x089070).
- The start banner (LEVEL nn and GAME START!) runs while [0x160F] ≤ 0x59, i.e. for 90 game
  frames; then the clock and the capsule control start (`returncapsule_draw_start_banner`
  0x089174).
- There is a level-select screen (mode [0x1603] = 1, `returncapsule_level_select` 0x088A1F:
  Up/Down change the level 1–18, wrapping, once per press; A starts play), but no code sets the
  mode to 1: `returncapsule_init` stores 0 (0x0889ED) and the select screen itself stores 0
  (0x088A96). So the game always starts at level 1 *(code; observed: starting the game shows LEVEL
  01 play at once)*. With `MYAC_POKE="1603=1@3"` the select screen appears; two Up presses chose
  level 3 and A started it *(observed)*. See [Games: unused content](../unused-content-games.md).

## Controls

| Button | Action |
|--------|--------|
| D-pad | slide the capsule until it hits a block *(observed)* |
| B | restart the level *(observed)* |
| A | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL nn → GAME START! → play → (lost) restart *(observed)*. Play → clear → next level; after
level 18 the exit *(code)*. Landing on the pad was not achieved in the emulator.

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

A level-select screen that nothing opens (see Rules) *(code, observed with a RAM poke)*. The
dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) found
nothing else.

## Notes for ports

- 2-frame wait *(code)*. No background music *(observed)*.

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `returncapsule_main` | 0x0889F5 | per-frame handler |
| `returncapsule_init` | 0x088915 | on entry: 13 palette sets, TEXT map, sprite clear, start values 0x1601–0x1628 |
| `returncapsule_level_select` | 0x088A1F | mode 1: level select (not reached, see Rules) |
| `returncapsule_play` | 0x089070 | play frame: load, board, banner, clock, control, clear |
| `returncapsule_load_level` | 0x088B0A | level tables → object records |
| `returncapsule_draw_board` | 0x088DBF | blocks, pads and capsule by object kind |
| `returncapsule_draw_start_banner` | 0x089174 | LEVEL nn and GAME START! |
| `returncapsule_draw_clock` | 0x08927C | the mm:ss clock |
| `returncapsule_control` | 0x071596 | D-pad: slide the capsule (sfx 0x52) |
| `returncapsule_check_clear` | 0x072622 | clear test |
| `returncapsule_animate_goal` | 0x0724C6 | goal pad animation once no kind-4 object is left |
| `returncapsule_count_down_block` / `returncapsule_draw_block_burst` | 0x072515 / 0x0726D4 | numbered block 6 → 0, burst |
| `returncapsule_check_warp` | 0x072783 | warp pair |
| `returncapsule_deflect` | 0x072988 | right-angle turn by a block's orientation |
| `returncapsule_tick_clock` | 0x072A29 | 30 ticks a second |
| [0x1600] | RAM | frame counter of the screen (−1 restarts it) |
| [0x1601] | RAM | level 1–18 |
| [0x1603] | RAM | mode: 1 level select, else play |
| [0x160A] | RAM | 1 = level clear |
| [0x1612] / [0x1613] | RAM | clock |

## Open questions

- Whether landing on the pad is enough or the capsule must also be stopped there by a block; how
  the "no kind-4 object left" test in `returncapsule_check_clear` fits with the goal pad coming
  alive at the same point; what sets a numbered block off. (Answered: 18 levels; kind 4 is read as
  the numbered blocks *(code)*.)
