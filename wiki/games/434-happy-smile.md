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
aim is to make every head smile *(code, observed)*. See also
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
- The heads sit on a plain 4 × 6 grid with the four corner places left empty, which gives the
  rows of 4, 6, 6 and 4; the top and bottom rows are not staggered but line up with columns 2–5
  of the middle rows *(observed; code: see Rules)*.
- A blue bracket marks the selected head. A toggled the selected head and its neighbours above,
  below, left and right (an earlier note described the neighbours as reaching into a staggered
  row; the code uses only the four orthogonal neighbours), and the counter went up by one
  (0 → 1 → 2 → 3).
- Level 1 has five frowning heads in a plus shape around row 2, column 4. With the bracket moved
  there (Down, Right, Right) one A press made every head smile, the counter showed 1, and
  **LEVEL 2** started with the counter at 0 *(observed, frames 420–850)*.
- B restored the starting layout and reset the counter to 0.

### Rules

*(code, bank 5)* Same engine as [Funny Face](433-funny-face.md).

- **20 levels** ([0x1602] = level − 1). Each level's 24 head values (4 rows × 6; the four corner
  places unused, so 20 heads) are copied from the table at 0xD974 + level × 0x18
  (`happysmile_load_board` 0x08BFF7). Level 1's entry has 1 at row 1 column 4, row 2 columns 3–5
  and row 3 column 4, the five frowning heads seen on screen, so **1 is a frowning head**.
- A adds 1 to the counter (wrapping after 99), plays sfx 0x3E/0x3F and flips the head and its
  up/down/left/right neighbours in the 4 × 6 grid (`happysmile_flip` 0x08C6EF).
- **Solved** when no head is 1 (frowning) and none is animating: state 3 and sfx 0x13
  (`happysmile_update_board` 0x08C569). After the clear animation the next level; after level 20
  the game exits to the catalog (`happysmile_level_clear` 0x08C2AA). There is no move limit.
- B reloads the board and resets the counter and the bracket (`happysmile_restart_level`
  0x08C0AB).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the bracket *(observed)* |
| A | toggle the head and its neighbours *(observed)* |
| B | restart the level *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL n → play → solved → LEVEL n + 1 *(observed)*; after level 20 the exit *(code)*.

## Graphics

*(observed)* A jungle clearing with stone basins, mushrooms and leaves; round head sprites in two
expressions; orange-and-yellow HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, 2 400 frames)* 41–89 sample starts per 300 frames, rising
during the run, 17 distinct waves; none while the pause box was up.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- 2-frame wait *(code)*. Neighbours are the four orthogonal places of the 4 × 6 grid *(code)*.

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
| `happysmile_update` | 0x094A7C | game logic step: switch on the state |
| `happysmile_draw` | 0x094964 | sprite drawing |
| [0x1600] | RAM | frame counter (0 = set up the screen) |
| `happysmile_restart_level` | 0x08C0AB | B and set-up: board, counter, bracket |
| `happysmile_load_board` | 0x08BFF7 | 24 values from table 0xD974 |
| `happysmile_flip` | 0x08C6EF | A: counter + 1, flip the head and its neighbours |
| `happysmile_update_board` | 0x08C569 | animations; solved test |
| `happysmile_level_clear` | 0x08C2AA | clear animation, next level or exit |
| [0x1602] | RAM | level − 1 |
| [0x1604] | RAM | state: 0 banner, 1 play, 3 clear |
| [0x1605] | RAM | press counter |
| [0x1608] / [0x1609] | RAM | bracket row / column |
| 0x160A | RAM | 4 × 6 heads of 4 words |

## Open questions

- None left from the earlier list (orthogonal neighbours, all smiling, 20 levels).
