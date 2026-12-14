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
  **1100** with a small icon at the top right (the level's **target score**, see below; it did not change in 2 700
  frames).
- The screen shows three or four full-width shelves in pastel colours (blue, green, tan, purple)
  with strawberries, cherries and cakes on them; the bottom shelf holds big ice-cream sundaes.
- A second, identical monkey is on the same shelf at the start and walks beside the player's
  monkey at times. Whether it is the "brother" (a partner) or an opponent was not determined.
- *(Tenth pass, code.)* A kind-7 walker object stops at fixed x points (0xA00, 0x1B80, 0x2D00
  one way; 0x2300, 0x3480, 0x4600 the other) and, if a fruit lies 0x500 ahead on its shelf, goes
  for it about half the time (([0x16C0] & 7) > 3) (`monkeybrothers_walker_find_fruit` 0x0434BD).
  That this walker is the second monkey, taking fruit in competition with the player, is
  *inferred*.
- The purple frieze across the top is drawn only when the top of the field scrolls into view
  (`monkeybrothers_draw_top_border` 0x040449) *(code; observed)*.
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
state 6 with sound 0x45, which sets the level back to 1.

*(Eighth pass, code.)* The value at the top right is the level's **target score**: 1100, 1300,
1900, 2300, 2600, 3000 and 3500 on levels 1–7 (data 0xDD83, `monkeybrothers_level_vars_init`
0x040353; observed: the target word [0x165D] was set to 0x44C = 1100 at frame 1, written at
0x04038B). A level ends when no fruit is left: with the score at or above the target it goes on to
the next level (sfx 8), otherwise it is game over (sfx 0x45, state 6). Losing all lives also gives
state 6. After level 7 state 5 shows the final message and returns to the menu
(`monkeybrothers_msg_final_then_exit` 0x07327D). So state 6 is the loss and state 5 the win. The
game has **7 levels** and starts with 3 lives.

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
| [0x165B] / [0x165C] / [0x165D] | RAM | lives (3) / score / target score |
| `monkeybrothers_level_vars_init` | 0x040353 | lives, score, target by level |
| `monkeybrothers_msg_final_then_exit` / `monkeybrothers_msg_gameover_then_exit` | 0x07327D / 0x0731FB | state 5 final message / state 6 game over |
| `monkeybrothers_walker_find_fruit` | 0x0434BD | kind-7 walker: stops and goes for fruit (probably the second monkey) |
| `monkeybrothers_draw_top_border` | 0x040449 | purple frieze at the top of the field |

## Open questions

- Who is the second monkey? Probably the kind-7 walker that goes for fruit on its shelf
  *(inferred from code; see Gameplay)*. (Answered: 1100 is the level-1 target score *(code, observed)*.)
- What scores the +100 (the shelf climbed, or the fruit)?
