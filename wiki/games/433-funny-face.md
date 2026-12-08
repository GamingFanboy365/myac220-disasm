# Funny Face (FUNNY FACE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 433 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → PUZZLE, entry 31 of 36 ([docs/game-list.md](../../docs/game-list.md#mini-game--puzzle)) |
| Start it | `myac220emu ROM -c 433` |

A tile-flipping puzzle on a 4 × 4 grid: each tile shows either a girl's face or a gold star, and
pressing A on a tile flips it together with its neighbours above, below, left and right
*(observed)*. That is the rule of Lights Out (Tiger Electronics, 1995), whose aim is to switch
every light off (checked with a web search:
[Wikipedia, "Lights Out (game)"](https://en.wikipedia.org/wiki/Lights_Out_(game))); which picture
the board must end on here was not determined. See also [Happy Smile](434-happy-smile.md).
Program 0x52 also runs [Pass Maze Road](437-pass-maze-road.md),
[Return Capsule](440-return-capsule.md), [Telescope Pole](441-telescope-pole.md),
[Fly Through Flowers](431-fly-through-flowers.md), [Full Moon Night](432-full-moon-night.md),
[Monkey Brothers](436-monkey-brothers.md), [Icecream](435-icecream.md),
[Fish Killer](430-fish-killer.md), [Pinball](438-pinball.md), [Polar Bear](439-polar-bear.md) and
[Color Stone Loops](442-color-stone-loops.md).

Code entry points *(code, bank 5)*:

- `main` case 433 at 0x08FC92 calls **`funnyface_main` (0x095CA2)**, then the battery icon
  routine, sets 0x1FEE and calls `wait_frames` with argument 2 (call at 0x08FC9B).
- The twin case 533 at 0x08FCA0 reads the return catalog from [0x215B] and calls
  `exit_to_catalog`.
- `funnyface_main` calls `sound_play_music` (0x08CBF2) at 0x095D42 *(code)*.

## Gameplay

*(observed)*

- "Level 1" banner. A glass panel at the right shows **Level 1** and **Flips 0**.
- 16 tiles: faces (a girl with hair buns, pink frame) and stars (a gold star in a blue round
  frame). Level 1 starts with five or six stars.
- A green corner bracket marks the selected tile. A turns the selected tile and its four
  orthogonal neighbours (fewer at the edges) with a spinning animation, and **Flips** goes up by
  one.
- B restored the level's starting layout and set Flips back to 0.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the bracket *(observed)* |
| A | flip the tile and its neighbours *(observed)* |
| B | restart the level *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level n → play *(observed)*. A solved board was not reached.

## Graphics

*(observed)* A blue sunburst background with large gold stars at the corners; glossy tile
sprites; pink and white rounded HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 27–54 sample starts per 300 frames, 12
distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. A press made just after the level banner was ignored *(observed)*.

### Code map

*(code, bank 5)* One small frame-loop engine shared with the other games of this group (Polar Bear,
Icecream, Happy Smile, Funny Face, Earn Stars): on entry the game RAM 0x1600.. (0x3B words) is
cleared and the random generator seeded from the frame counter [0x2044]; then every frame the
screen set-up (only while [0x1600] is 0), input, update and drawing run.

| Routine or RAM | Address | Role |
|---|---|---|
| `funnyface_main` | 0x095CA2 | per-frame handler |
| `funnyface_init` | 0x095CCD | RAM clear, srand, music 10 |
| `funnyface_screen_setup` | 0x09503E | palette, TEXT layer 0 map, start-up routines, fade-in |
| `funnyface_read_input` | 0x0950BB | reads the D-pad, A and B |
| `funnyface_update` | 0x09515F | game logic step *(inferred from its place in the frame)* |
| `funnyface_draw` | 0x09508B | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |

## Open questions

- Target picture (all faces or all stars); whether a flip limit or par exists.
