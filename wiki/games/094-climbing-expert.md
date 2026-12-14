# Climbing Expert

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 94 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 10 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 94` |

A climbing game: a climber goes up green vines on the front of a tall building, picking up coins
and avoiding things that fall or fly past *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Follow Me](095-follow-me.md), On Fire, [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 94 at 0x0C3D09 calls **`climbingexpert_main` (0x068DA9)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 194 at 0x0C3D17 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: **SCORE 0000**, **TIME 01:10** counting down and **LEVEL 01** in three boxes
  at the top.
- The building front has arched windows with flower boxes and three vertical vines. The view
  scrolls upwards as the climber climbs.
- Columns of gold coins hang beside the vines. The score rose 0 → 50 → 80 → 110 → 130 → 140 by
  frame 1600 (steps of 10 and more).
- Hazards seen: white birds flying across, a black bomb falling, and an orange arrow marker at
  the top edge before something drops (*inferred*: a warning).
- The clock runs at about real time (01:10 at frame 200, 00:31 at frame 2600). No level end or
  game over was reached.

### Rules *(code, bank 1, seventh pass)*

- **Climbing is automatic.** The climber climbs by himself at speed [0x1613]; Up, A and B are
  never read (`climbingexpert_player_input` 0x069127). Left/Right, newly pressed, either sidestep
  to the other side of the same vine or jump to the next vine: there are three vines with two
  columns each (columns 0–5). Near the top the game steers him to the middle vine by itself.
- **Coins** in the climber's column give **10** points each (sfx 0x24,
  `climbingexpert_coin_collect` 0x06A500). **Speed items** raise the climb speed by one, up to 6
  (`climbingexpert_speed_item_collect` 0x06A5F4, sfx 0x89).
- **Hazards**: flower boxes on the window sills, three kinds of falling objects and bombs. Any of
  them in the climber's column hits him: he slides down 10 pixels a step and starts again from
  speed 0 (`climbingexpert_player_hit` 0x069D5E, sfx 0x75); a bomb also flashes the palette
  (sfx 0x2B, `climbingexpert_bomb_hit` 0x06AFAB). Hits cost no life and no time directly, only
  height and speed. Orange arrows at the top edge warn of the columns where something is about
  to drop (`climbingexpert_draw_warning_arrows` 0x069F2B).
- **Time.** The level clock (01:10 at the start of level 1, *observed*) loses a second each second;
  from 9 s down each second beeps (sfx 0x10), and when it runs out the level is lost
  (`climbingexpert_draw_timer` 0x06958E).
- **Goal.** At height 0x1CB5 the climber reaches the roof and the level is cleared
  (`climbingexpert_player_update` 0x0696FF, `climbingexpert_player_at_top` 0x069E50).
- The plants and furnishings in the windows are decoration only *(observed: hiding
  `climbingexpert_draw_decor` 0x06B593 removes them)*.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and describes climbing each level to the top floor within a
time limit.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | sidestep round the vine, or jump to the next vine *(observed: Left moved the climber to the left vine; code 0x069127)* |
| Up, A, B | nothing: the climber climbs by himself *(code; observed: with Up, A or B held from frame 300 to 900 the height [0x1605] at frame 900 was 0x04A4, the same as with no input)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. In code: LEVEL n → play → level clear → next level, with **4
levels** and two final banners after the fourth; a lost level shows a banner, then GAME OVER and
the menu (no retry) *(code, bank 1)*. Only the clock running out loses a level; hits only knock
the climber down *(code, seventh pass)*.

## Graphics

*(observed)* A cream-coloured facade with pink frames and windows, purple night sky at the left
edge, green vines; small sprites for the climber, coins, birds and pots.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 93–106 sample starts per 300 frames throughout. Most
started waves: 0x1C18EF, 0x1E0DB5, 0x1BA053.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `climbingexpert_main` / `climbingexpert_init` | 0x068DA9 / 0x068DFF | per-frame handler / set-up on entry |
| `climbingexpert_setup_level` | 0x068E73 | state 0: scene and variables for the level |
| `climbingexpert_level_intro` | 0x0693D8 | state 1: LEVEL banner |
| `climbingexpert_play` | 0x069072 | state 2: one frame of play |
| `climbingexpert_level_clear` / `climbingexpert_all_clear_exit` | 0x069095 / 0x069264 | state 3: next level / state 4 after level 4 |
| `climbingexpert_lose_banner` / `climbingexpert_game_over_exit` | 0x0692F6 / 0x069360 | states 6 and 5: lost → GAME OVER → menu |
| [0x1601] / [0x1600] | RAM | screen state / frames in the state |
| [0x1602] | RAM | level (4 levels) |
| `climbingexpert_player_input` / `climbingexpert_player_update` | 0x069127 / 0x0696FF | Left/Right only; climbing and scrolling |
| `climbingexpert_player_hit` | 0x069D5E | hit: slide down, speed back to the start |
| `climbingexpert_coin_collect` / `climbingexpert_speed_item_collect` | 0x06A500 / 0x06A5F4 | +10 / speed + 1 (max 6) |
| `climbingexpert_check_hazards` / `climbingexpert_check_pickups` | 0x06B91A / 0x06B954 | hazards and pick-ups in the climber's column |
| `climbingexpert_flowerbox_hit` / `_faller_a_hit` / `_faller_b_hit` / `_faller_c_hit` / `_bomb_hit` | 0x06A6EA / 0x06AA15 / 0x06ACDF / 0x06B297 / 0x06AFAB | the five hazard kinds |
| `climbingexpert_draw_warning_arrows` | 0x069F2B | orange warning arrows |
| `climbingexpert_draw_timer` | 0x06958E | clock; beeps from 9 s; out of time → lost |
| `climbingexpert_script_spawn` | 0x06B77A | objects from the level script as the view climbs |
| 0x160D / [0x1613] / [0x1605] | RAM | climber record / climb speed / height (top 0x1CB5) |
| [0x1603] / [0x1607] | RAM | score / seconds left |

## Open questions

- What the roof and goal sprite look like (not reached in play). (Answered from code: a hit slides
  the climber down and resets his speed.)
