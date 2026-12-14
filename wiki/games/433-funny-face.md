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
[Wikipedia, "Lights Out (game)"](https://en.wikipedia.org/wiki/Lights_Out_(game))). Here the board
is solved when no star is left, i.e. every tile shows a face *(code, observed)*. See also [Happy Smile](434-happy-smile.md).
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
- Level 1 has five stars in a plus shape (row 2 column 3 and its four neighbours). Moving the
  bracket there (Down, Right, Right) and pressing A once turned all five to faces; Flips showed 1,
  a shower of small stars ran over the board, and **Level 2** started with Flips 0 and a new
  layout *(observed, frames 420–800)*.

### Rules

*(code, bank 5)*

- **25 levels** ([0x1602] = level − 1). Each level's 16 tiles are copied from the table at
  0xD7CE + level × 16 (`funnyface_load_board` 0x08D74D). States [0x1604]: 0 level banner, 1 play,
  3 level clear (2 is unused).
- A tile is 0 (face), 1 (star) or 2/3 while turning. A on the selected tile adds 1 to Flips
  (wrapping after 99), plays sfx 0x3E or 0x3F by the tile's side, and turns the tile and its
  up/down/left/right neighbours inside the 4 × 4 board (`funnyface_flip` 0x08DE06). The bracket
  wraps at the edges (row/column 0–3).
- **Solved** when no tile shows side 1 (the star) and none is turning: state 3 and sfx 0x14
  (`funnyface_update_board` 0x08DC5A). After the clear animation the next level; after level 25
  the game exits to the catalog (`funnyface_level_clear` 0x08D9A4).
- There is no flip limit or par: Flips is only a counter. B reloads the board and sets Flips and
  the bracket to 0 (`funnyface_restart_level` 0x08D7F5).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the bracket; it wraps at the edges *(observed; wrap from code)* |
| A | flip the tile and its neighbours *(observed)* |
| B | restart the level *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level n → play → solved → Level n + 1 *(observed)*; after level 25 the exit *(code)*.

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
| `funnyface_update` | 0x09515F | game logic step: switch on the state |
| `funnyface_draw` | 0x09508B | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |
| `funnyface_restart_level` | 0x08D7F5 | B and set-up: board, Flips and bracket reset |
| `funnyface_load_board` | 0x08D74D | 16 tiles from table 0xD7CE |
| `funnyface_flip` | 0x08DE06 | A: Flips + 1, turn the tile and its neighbours |
| `funnyface_update_board` | 0x08DC5A | turning animation; solved test |
| `funnyface_level_clear` | 0x08D9A4 | clear animation, next level or exit |
| [0x1602] | RAM | level − 1 |
| [0x1604] | RAM | state |
| [0x1605] | RAM | Flips |
| [0x1607] / [0x1608] | RAM | bracket row / column |
| 0x1609 | RAM | 4 × 4 tiles of 3 words |

## Open questions

- None left from the earlier list: the target is all faces, and there is no flip limit or par
  *(code)*.
