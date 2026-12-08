# Monkey Brothers

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 436 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → ACTION, entry 32 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 436` |

A vertical platform game in a sweet shop: a monkey in a red cap walks along long shelves of
desserts and jumps from shelf to shelf upwards, picking up fruit *(observed)*.

Program 0x52 is shared with 12 other games: Fish Killer, [Fly Through Flowers](431-fly-through-flowers.md), [Full Moon Night](432-full-moon-night.md), Funny Face, Happy Smile, Icecream, Pass Maze Road, Pinball, Polar Bear, Return Capsule, Telescope Pole, Color Stone Loops. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 436 at 0x08FCD4 calls **`monkeybrothers_main` (0x095697)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 536 at 0x08FCE5 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "Level 1", then "Start!". HUD: three hearts and a score **0000** at the top left, and a value
  **1100** with a small icon at the top right (a bonus or timer; it did not change in 2 700
  frames).
- The screen shows three or four full-width shelves in pastel colours (blue, green, tan, purple)
  with strawberries, cherries and cakes on them; the bottom shelf holds big ice-cream sundaes.
- A second, identical monkey is on the same shelf at the start and walks beside the player's
  monkey at times. Whether it is the "brother" (a partner) or an opponent was not determined.
- Up made the monkey jump to the shelf above, the view scrolled up by one shelf, and "+100"
  appeared with the score going to 0100.
- After A a small dark object flew from the monkey to the right (frame 384).
- No heart was lost and no level end was reached.

No description of this title was found in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for the other Mini
Game articles.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| Up | jump to the shelf above *(observed)* |
| A | throw something forward *(observed once; not confirmed)* |
| B | no visible effect *(observed)*; not read by the input routine, which reads Up, Down, Left, Right and A only *(code, `monkeybrothers_read_input` 0x040000)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Level 1 → Start! → play *(observed)*.

In code *(bank 5)* the state [0x1600] is 0 level set-up, 1 level banner, 2 Start! message, 3 play,
4 level clear (message, then the next level); `monkeybrothers_check_level_end` (0x073816) picks one
of three outcomes in play: next level (level [0x165A] + 1, state 4), state 5 with sound 8, or
state 6 with sound 0x45, which sets the level back to 1. Which of 5 and 6 is the loss was not
checked.

## Graphics

*(observed)* Pastel shelves with faint patterns, dessert sprites, a vertical scroll by one
shelf height when the monkey climbs.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 70–86 sample starts per 300 frames throughout. Most started
waves: 0x19DC74, 0x1BC9E6, 0x19CF7E.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `monkeybrothers_main` | 0x095697 | per-frame handler |
| `monkeybrothers_level_setup` | 0x072A55 | state 0 |
| `monkeybrothers_level_banner` / `monkeybrothers_msg_start` | 0x073043 / 0x07312B | states 1 / 2 |
| `monkeybrothers_read_input` | 0x040000 | state 3: D-pad and A |
| `monkeybrothers_check_level_end` | 0x073816 | level end outcomes |
| `monkeybrothers_level_clear` | 0x073184 | state 4 |
| `monkeybrothers_draw_scene` | 0x072AB6 | playfield, objects, HUD (score, hearts) |
| [0x1600] | RAM | state 0–6 |
| [0x165A] | RAM | level |

## Open questions

- Who is the second monkey? What is the 1100 at the top right?
- What scores the +100 (the shelf climbed, or the fruit)?
