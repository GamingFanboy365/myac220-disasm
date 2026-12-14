# Rescue Pets

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 78 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 8 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 78` |

A catching game: a boy on a skateboard holds a stretcher over his head and bounces pets that
jump from a big tree across the screen to a landing spot on the right *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), Build Road, Castle Smasher, Escape The Trap, [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), Puzzle Connection, Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 78 at 0x08E318 calls **`rescuepets_main` (0x06A42E)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 178 at 0x08E326 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: a heart with **×3** at the top left, a score **00000** and a clock **02:00**
  at the top right, and **GOAL 2000** at the bottom left.
- Hamsters, cats and other small animals drop in from the left and from the tree. A pet that lands
  on the stretcher bounces off to the right; one that reaches the pile at the bottom right is
  saved.
- Each saved pet gave **100** points (00100 at frame 500, 00200 at frame 700).
- A pet that falls to the ground costs a heart. The hearts went 3 → 0 by frame 1300 and "GAME
  OVER" followed at frame 1400; the game then left to the menu (frame 1435, `-c 78`).
- The clock counts down at about real time (02:00 at frame 200, 01:43 at frame 1300).
- Reaching the goal of 2 000 points was not tried.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and describes catching pets that jump from a roof with a
stretcher and bouncing them several times into an ambulance.

*(code, bank 4, tenth pass)*

- Each saved pet is **100** points; at the level's goal (2000 on level 1, table 0xC88E) the level
  is cleared (`rescuepets_pet_saved` 0x06B04A) *(code; GOAL 2000 observed)*.
- A pet lying on the ground costs a life; at 0 lives comes state 7, game over
  (`rescuepets_pet_hit_ground` 0x06ADD5). A falling bonus item caught by the boy gives one life
  (`rescuepets_catch_bonus` 0x06B8B5).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the boy *(observed)* |
| A, B, Up, Down | not determined (no visible effect in the generic run) |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play → GAME OVER → menu *(observed)*.

## Graphics

*(observed)* A forest scene with a huge old tree, a sky band at the top, a stone wall at the
left, grass at the bottom and a yellow pile at the bottom right; small cartoon pets.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 96–121 sample starts per 300 frames while the game ran.
Most started waves: 0x17A6A3, 0x18782D, 0x1874C7.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- After GAME OVER the game exits on its own.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `rescuepets_main` / `rescuepets_init` | 0x06A42E / 0x06A49D | per-frame handler / set-up on entry (music 0x17) |
| `rescuepets_load_level` | 0x06A50F | state 0: backgrounds, level variables, time |
| `rescuepets_state_intro` | 0x06A65D | state 1: LEVEL banner (0x06A927) |
| `rescuepets_state_play` / `rescuepets_update_timer` | 0x06A669 / 0x06B5F1 | state 2: play; time − 1 every 30 game frames |
| `rescuepets_state_level_clear` | 0x06A6C6 | state 3: next level or state 4 |
| `rescuepets_state_time_up` | 0x06A746 | state 6: time up → menu |
| `rescuepets_state_game_over` | 0x06A8B0 | state 7 (cause not identified) → menu |
| `rescuepets_state_game_complete` | 0x06A843 | state 4: final banner → menu |
| [0x1601] / [0x1600] / [0x1602] | RAM | state / frames in the state / level |
| [0x1606] | RAM | time left (m:ss) |
| `rescuepets_pet_saved` / `rescuepets_pet_hit_ground` / `rescuepets_catch_bonus` | 0x06B04A / 0x06ADD5 / 0x06B8B5 | +100 and goal / life lost, game over / bonus life |

## Open questions

- (Answered: reaching the level's goal clears it, and losing the last life to a pet on the ground
  sets the game-over state 7 *(code)*.) Time up shows its own banner and returns to the menu *(code,
  `rescuepets_state_time_up` 0x06A746)*. The clock steps every 30 game frames, i.e. once a second
  at the 2-frame wait, as observed.
