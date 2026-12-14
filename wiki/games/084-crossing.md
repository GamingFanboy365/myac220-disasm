# Crossing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 84 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 9 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 84` |

A frog crossing game: the frog starts on a stone bank at the bottom and must cross a busy road and
then a river of floating logs to reach the grassy bank at the top *(observed)*.

Program 0x13 is shared with 13 other games: [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, [Crazy Push](091-crazy-push.md), Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), On Fire, [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 84 at 0x0C3C3D calls **`crossing_main` (0x04C35A)**, then `menu_draw_battery`, sets
  0x1FEE and 0x1FEF (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 184 at 0x0C3C4E runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **TIME 99** counting down at the top centre; frog icons (lives, three) at the bottom left
  and five star icons at the bottom right.
- The road has three lanes of cars and ambulances moving at different speeds and directions.
- Above the road a strip of lily pads and orange turtle shells, then the river with logs, some
  carrying small frogs or leaves, then the far bank with grass and a purple flower.
- The clock runs at about real time (99 at frame 100, 59 at frame 2600).
- No crossing was completed in the scripted runs. In code the five stars are the **five homes**
  ([0x160A]–[0x160E], set empty by `crossing_reset_round` 0x048F98, drawn by
  `crossing_draw_hud_messages` 0x04BFE1) *(code, bank 1)*.
- *(code)* TIME drops one step every 30 game frames, i.e. every 60 frames at the 2-frame wait: real
  seconds, as observed. At 0 a time-up message shows. Each level starts with 3 lives, TIME 99 and
  empty homes; there are **8 levels** ([0x1600] 0–7), each with its own lane set-up.
- *(code, bank 1, tenth pass; level 2–7 objects observed with `-c 84` and
  `MYAC_POKE` setting the level at frame 30)* **What each level adds.** The road always has 20
  cars in four rows (y 0x8C, 0xA0, 0xB4, 0xC8; three lanes were seen in play). The river and the
  strip differ by level (`crossing_setup_*` and `crossing_*_update_*` routines,
  0x0484DE–0x04AD62):
  - **crocodiles** on levels 3, 4 and 6: landing toward the head end, or near it while the jaws
    are open, kills the frog (`crossing_river_update_l3` 0x04AD62; head and jaws inferred);
  - **sinking pads** (frames 8–0x0B) on levels 6–8, which start sinking when the frog lands
    (`crossing_river_update_l6` 0x0497F8, `crossing_river_update_l7_l8` 0x049D57);
  - **spike traps** on levels 2 and 5: frame 0 is safe, frames 1–2 kill, the frame steps every
    30–59 frames (`crossing_traps_update_l2` 0x04A15D, `crossing_traps_update_l5` 0x04A312);
  - **crumbling tiles** on level 5: a frog may stand 16 frames on an intact tile before it breaks,
    and falls 16 frames later; a broken tile kills at once (`crossing_tiles_update_l5`
    0x04A4C7);
  - **shell creatures** on levels 2 and 5, deadly to touch (`crossing_shells_update_l2`
    0x04A6D2).
- *(code, tenth pass)* **Drowning:** in a river row the frog rides the object it overlaps; over
  none it drowns (sfx 0x6D and 0x6E), and carried past x 9 or 0x136 it dies
  (`crossing_river_update_l1` 0x04AB26).
- *(code, tenth pass)* **Homes:** five frogs home clear the level (message 0x0C). Level 7 accepts
  a frog home only at x 0x38–0x7F or 0xB8–0xFF and level 8 only at 0x70–0xB8 (message 0x0D);
  elsewhere the frog dies (`crossing_frog_reach_home` 0x04B684).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to jump, and the aim as getting the frog safely to the
other side.

## Controls

| Button | Action |
|--------|--------|
| Up | hop forward one lane per press *(observed: three presses, three hops)* |
| Left / Right | hop sideways *(observed for Right)* |
| Down | hop back *(inferred)* |
| A | no visible effect *(observed, one press)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. No round end or game over was reached in play; the code has
messages for the round events (codes 0x0B–0x0F, one of them time up) and 8 levels.

## Graphics

*(observed)* A wide river of bright blue water with log sprites, a dark road with dotted lane
lines, brick banks; small vehicle sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 84 -f 2700`)* 82–109 sample starts per 300 frames over
the whole run (84, 83, 87, 103, 109, 95, 92, 82, 88): the music keeps going. An earlier emulator
build lost the music when a song looped, at about frame 1800 here; that is fixed
([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1E7AFF, 0x1E0A4F, 0x1B5C93.

## Unused content

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists one unreached 787-word routine in bank 1 (0x04B17E) that draws sprites from the record at [0x218B] and plays effect 110 *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1; game record at 0x1600, pointer [0x218B])*

| Routine or RAM | Address | Role |
|---|---|---|
| `crossing_main` / `crossing_init` | 0x04C35A / 0x04B491 | per-frame handler (table 0xC798) / set-up on entry |
| `crossing_river_update_l1` / `_l3` / `_l4` / `_l6` / `_l7_l8` | 0x04AB26 / 0x04AD62 / 0x0493FE / 0x0497F8 / 0x049D57 | river rows: riding, drowning, crocodiles, sinking pads |
| `crossing_traps_update_l2` / `_l5`, `crossing_tiles_update_l5`, `crossing_shells_update_l2` | 0x04A15D / 0x04A312, 0x04A4C7, 0x04A6D2 | spike traps, crumbling tiles, shell creatures |
| `crossing_frog_reach_home` | 0x04B684 | frogs home; five clear the level; narrow homes on levels 7–8 |
| `crossing_level1_frame` … `8` | 0x04BD59 … 0x04BFCD | one frame of each level |
| `crossing_setup_level1` … `8` | 0x04BD1C … 0x04BF89 | once per level: round reset, lanes |
| `crossing_reset_round` | 0x048F98 | homes empty, lives 3, TIME 99 |
| `crossing_frog_reset` / `crossing_frog_update` | 0x048FE5 / 0x04B8A5 | frog back to the start / D-pad hops |
| `crossing_draw_hud_messages` | 0x04BFE1 | life icons, homes, messages |
| `crossing_update_timer` | 0x04C24A | TIME −1 every 30 game frames; 0 = time up |
| [0x1600] | RAM | level 0–7 (10 = leave) |
| [0x1607] / [0x1610] | RAM | time (99) / lives (3) |
| [0x160A]–[0x160E] | RAM | the five homes (stars), 2 = empty |
| [0x1604] / [0x1606] | RAM | 100 while playing / message code |

## Open questions

- What does A do? (The stars are the homes *(code)*.) The exact level-end and game-over flow
  through the message codes was not traced.
