# Happy Smile (HAPPY SMILE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 434 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 32 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 434` |

A face-flipping puzzle: twenty bald cartoon heads in rows of 4, 6, 6 and 4; each is either
smiling or frowning, and pressing A on one changes it and the heads around it *(observed)*. This
is a Lights Out-style toggle puzzle (rule of the 1995 Tiger Electronics game, checked with a web
search: [Wikipedia, "Lights Out (game)"](https://en.wikipedia.org/wiki/Lights_Out_(game))); the
aim here is probably to make every head smile *(inferred from the name)*. See also
[Funny Face](433-funny-face.md), which uses the same idea on a 4 × 4 grid. Program 0x52 also runs
[Pass Maze Road](437-pass-maze-road.md), [Return Capsule](440-return-capsule.md),
[Telescope Pole](441-telescope-pole.md), [Fly Through Flowers](431-fly-through-flowers.md),
[Full Moon Night](432-full-moon-night.md), [Monkey Brothers](436-monkey-brothers.md),
[Icecream](435-icecream.md), [Fish Killer](430-fish-killer.md), [Pinball](438-pinball.md),
[Polar Bear](439-polar-bear.md) and [Color Stone Loops](442-color-stone-loops.md).

Code entry points *(code, bank 5)*:

- `main` case 434 at 0x08FCA8 calls **`happysmile_main` (0x095BFB)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FCB1).
- The twin case 534 at 0x08FCB6 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.
- `happysmile_main` calls `sound_play_music` (0x08CBF2) at 0x095C9C *(code)*.

## Gameplay

*(observed)*

- "LEVEL 1" banner. HUD: **LEVEL 1** at top left and a press counter at top right (0 at the
  start).
- Each head is either a pale smiling face with open eyes or a pinker frowning face with shut eyes.
- A blue bracket marks the selected head. A toggled the selected head and several neighbouring
  heads (in the staggered layout these include heads in the rows above and below), and the
  counter went up by one (0 → 1 → 2 → 3).
- B restored the starting layout and reset the counter to 0.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the bracket *(observed)* |
| A | toggle the head and its neighbours *(observed)* |
| B | restart the level *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play *(observed)*. A solved level was not reached.

## Graphics

*(observed)* A jungle clearing with stone basins, mushrooms and leaves; round head sprites in two
expressions; orange-and-yellow HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 41–89 sample starts per 300 frames, rising
during the run, 17 distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. The exact neighbour set of the staggered rows was not mapped.

### Code map

*(code, bank 5)* One small frame-loop engine shared with the other games of this group (Polar Bear,
Icecream, Happy Smile, Funny Face, Earn Stars): on entry the game RAM 0x1600.. (0x6C words) is
cleared and the random generator seeded from the frame counter [0x2044]; then every frame the
screen set-up (only while [0x1600] is 0), input, update and drawing run.

| Routine or RAM | Address | Role |
|---|---|---|
| `happysmile_main` | 0x095BFB | per-frame handler |
| `happysmile_init` | 0x095C26 | RAM clear, srand, music 11 |
| `happysmile_screen_setup` | 0x094917 | palette, TEXT layer 0 map, start-up routines, fade-in |
| `happysmile_read_input` | 0x094994 | reads the D-pad, A and B |
| `happysmile_update` | 0x094A7C | game logic step *(inferred from its place in the frame)* |
| `happysmile_draw` | 0x094964 | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |

## Open questions

- Which heads count as neighbours; whether all-smiling is the goal; how many levels.
