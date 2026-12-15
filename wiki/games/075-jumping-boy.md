# Jumping Boy

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 75 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 7 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 75` |

A side-scrolling platform game against the clock: a monkey-like boy jumps between grassy ledges
over water, collecting gold and silver coins and blue diamonds *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), Build Road, Castle Smasher, Escape The Trap, [Motorboat](076-motorboat.md), Puzzle Connection, [Rescue Pets](078-rescue-pets.md), Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 75 at 0x08E2D0 calls **`jumpingboy_main` (0x092633)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame.
- The twin case 175 at 0x08E2E1 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: the boy's head with **×3** lives and a blue diamond icon at the top left, **SCORE** below
  it, **TIME 060** counting down in the middle and a coin counter **00/33** at the top right.
- The level starts with a blue spring-board at the bottom left. Grass ledges hold rows of gold
  and silver coins, diamonds and an item box marked with a letter. A purple carnivorous plant
  sits on one ledge, and a fish leaps out of the water.
- A life was lost at about frame 850 (×3 → ×2) and the clock carried on without resetting.
- From about frame 2200 the screen scrolled to the right, showing white fences and springs.
  By frame 2500 the counters showed **SCORE 0530** and **19/33** coins, and lives ×1.
- The clock ran at real time: 060 at frame 100, 051 at 700, 041 at 1300.
- The end of the level and the time-out were not reached in play.
- *(code, bank 4)* The coin counter is the **level goal**: when the coins taken reach the coins
  needed the level is cleared (`jumpingboy_draw_coins` 0x00E39F). Each of the **6 levels** has its
  own goal and TIME: 33/60, 34/50, 24/40, 32/35, 31/30 and 31/30 (coins / seconds,
  `jumpingboy_level_vars` 0x0649E6). Objects give +10 points, or +20 or +30 points and one coin
  (`jumpingboy_collect` 0x06541B). Falling off the bottom costs a life; at TIME 000 or with no
  lives left the game is over and returns to the menu. After level 6 an all-clear sign shows.
- *(code, bank 4, ninth pass)* **Item boxes** (sprite 0x90, the frame is the kind;
  `jumpingboy_update_item_boxes` 0x00F0BE), touched by the boy, with sfx 0x4B: kind 0 gives a life
  (up to 9); kind 1 gives a power-up ([0x1636] = 1, the boy drawn with a blinking sprite set), and
  that box comes back 0x168 ticks later; kind 2 enables a spinning second jump ([0x1637] = 1).
  *(observed)* With the routine hidden, the green box on level 1 is not drawn. Which kind the
  letter box seen on level 1 is was not checked.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to jump, with the aim of collecting what the scene asks
for by jumping.

- *(Tenth pass; code, and observed by patching each routine out with the level set in [0x162C].)*
  Level objects: ladders on levels 2 and 5 (`jumpingboy_draw_ladders` 0x00E51D), a floating log
  on level 1 (`jumpingboy_update_log` 0x00E60A), blue spring pipes on levels 1 and 4
  (`jumpingboy_draw_spring` 0x00E89D), a green bar on legs on levels 3 and 6
  (`jumpingboy_draw_bench` 0x00EA31) and sinking leaf platforms on levels 3–5
  (`jumpingboy_update_leaves` 0x00EBD8).
- *(Eleventh pass.)* Level 1 has a **crocodile** swimming between world x 0x1ED and 0x261; the boy
  can ride on its back (`jumpingboy_update_crocodile` 0x00E7CC) *(code; observed: patched out,
  the crocodile in the water goes)*.
- Levels 1 and 2 have **yellow flowers on green coil springs** that squash while the boy bounces
  on one (`jumpingboy_update_spring_flowers` 0x00EA91) *(code; observed: patched out, the spring
  flowers go)*.
- **Leaping fish** (13 records, none on levels 2 and 5) leap out of the water on a 0x21B-tick
  cycle with sfx 0x12. A fish touching the boy when he is not powered up knocks him off (action
  10, sfx 0x27) (`jumpingboy_update_fish` 0x00F31A, hit box `jumpingboy_fish_box` 0x08727B)
  *(code; observed: patched out, the fish goes)*.
- On levels 2 and 5 the boy **grabs a ladder** when he jumps into it (`jumpingboy_catch_ladder`
  0x065C0C) *(code)*.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(inferred from the Denver overview and from jumps seen during A presses)* |
| B, Up, Down | not determined |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once after a short fade *(observed)*. No title, level-clear or game-over screen
was reached in play. The code shows a level-number banner (state 1) before play, a level-clear
sign, a GAME OVER sign and an all-clear sign *(code)*.

## Graphics

*(observed)* A pale sky with clouds over green fields, thick grass ledges with soil edges, a
blue river at the bottom, white picket fences; small cartoon sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 117–164 sample starts per 300 frames to frame 2400. Most
started waves: 0x18782D, 0x16ACE9, 0x16ABD7.

## Unused content

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists three unreached routines in bank 4 (0x0658C0, 0x065A5E, 0x065B83; 695 words) on variables 0x162C and 0x163B–0x1649 *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every frame (wait argument 1).

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `jumpingboy_main` / `jumpingboy_init` | 0x092633 / 0x092661 | per-frame handler / set-up on entry |
| `jumpingboy_states` | 0x0926C6 | state switch on [0x1600]; TIME updated in every state |
| `jumpingboy_setup` / `jumpingboy_level_vars` | 0x086BBF / 0x0649E6 | state 0: map, objects; per-level coin goal and TIME |
| `jumpingboy_level_banner` | 0x00DE15 | state 1: level number |
| `jumpingboy_read_keys` | 0x087120 | D-pad, A, B; the boy's control |
| `jumpingboy_collect` | 0x06541B | +10; +20 and a coin; +30 and a coin |
| `jumpingboy_check_fall` | 0x066081 | fell off: life − 1, game over at 0 |
| `jumpingboy_update_item_boxes` | 0x00F0BE | item boxes: life, power-up (box returns after 0x168 ticks), spin jump |
| [0x1636] / [0x1637] | RAM | power-up on / spin jump on |
| `jumpingboy_update_time` | 0x00E1C9 | TIME − 1 every 60 frames; 000 → game over |
| `jumpingboy_draw_coins` | 0x00E39F | coin goal reached → level clear / all clear after 6 |
| `jumpingboy_state_game_over` / `_level_clear` / `_all_clear` | 0x00DEDE / 0x00DF5A / 0x00DFCB | states 4, 5, 6 |
| [0x162C] | RAM | level 1–6 |
| [0x1641] / [0x1642] | RAM | TIME seconds / frame count |
| [0x1643] / [0x1644] | RAM | coins taken / coins needed |
| [0x1640] / [0x163F] | RAM | score / lives |
| `jumpingboy_update_crocodile` / `jumpingboy_update_spring_flowers` / `jumpingboy_update_fish` / `jumpingboy_catch_ladder` | 0x00E7CC / 0x00EA91 / 0x00F31A / 0x065C0C | crocodile (level 1), spring flowers (levels 1–2), leaping fish, ladder grab (levels 2 and 5) |
| `jumpingboy_draw_ladders` / `jumpingboy_update_log` / `jumpingboy_draw_spring` / `jumpingboy_draw_bench` / `jumpingboy_update_leaves` | 0x00E51D / 0x00E60A / 0x00E89D / 0x00EA31 / 0x00EBD8 | level objects: ladders, log, spring pipes, bar on legs, sinking leaves |

## Open questions

- Which item kind the letter box on level 1 is. (Answered: item boxes give a life, a power-up or
  a spin jump *(code)*; 33 coins is level 1's goal, and TIME 000 ends the game *(code)*.)
