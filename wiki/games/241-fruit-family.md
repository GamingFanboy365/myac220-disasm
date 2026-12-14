# Fruit Family (FRUIT FAMILY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 241 |
| Program ID | 0x23 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 21 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 241` |

A tile-matching game with fruit pictures, laid out in stacks like mahjong tiles; matching pairs are
removed *(observed layout; the rule is from the Denver list)*. The Denver list compares it with Shanghai
mahjong; mahjong solitaire is played by removing matching pairs of free tiles until the board is empty
(checked with a web search: [Wikipedia, "Mahjong solitaire"](https://en.wikipedia.org/wiki/Mahjong_solitaire)).

Program 0x23 is shared with 10 other games: [Spring Mice](235-spring-mice.md), [Rope Skipping](236-rope-skipping.md), [Link Water Pipe](237-link-water-pipe.md), [Classic Tangram](238-classic-tangram.md), [Brain Age Test](239-brain-age-test.md), [Block Construction](240-block-construction.md), [Flag Match](242-flag-match.md), [Wonderful Pompon](244-wonderful-pompon.md), [Trampoline](253-trampoline.md), [Fishing](254-fishing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 241 at 0x080358 calls **`fruitfamily_main` (0x085E37)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 341 at 0x080366 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "START!!". The board shows two stacked blocks of cream tiles with fruit (grapes, melons, strawberries,
  apples, bananas, lemons, cherries) and a few single tiles between them.
- A pink magic wand is the cursor; it moves slowly with the D-pad. A tile was later drawn
  highlighted (a selection *(inferred)*). No pair was removed in the scripted runs and the score stayed 00000.
- HUD along the bottom: a magnet icon, a rocket icon, **Lv 1**, **Score 00000**. They are
  buttons pressed with the wand and A, not tools (see below).
- **The rocket restarts the level** *(observed)*: with the wand's tip moved onto the rocket
  (Left frames 300–334, Down 340–398) and A pressed at frame 430, the screen faded to black by
  frame 450 and a newly laid-out board appeared with a "Round" banner, still Lv 1, by frame 480.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad, A to confirm and B to use a tool; two tiles with the same picture are
  removed, and all must go within a time limit.

### Rules *(code, bank 2, seventh pass)*

- A on a tile picks it; a second matching tile removes the pair and adds to the score
  (`fruitfamily_select_tile` 0x06E12F; the matching rule is *inferred*).
- **Rocket button** (`fruitfamily_restart_button` 0x08166F): A with the wand on it starts the
  level again.
- **Magnet button** (`fruitfamily_magnet_button` 0x0816F0): A with the wand on it, while tiles are
  left and the score is above 0, removes one matching pair from the board for a cost of 30 points
  (not below 0), sfx 2.
- There are **10 levels** (`fruitfamily_play_frame` 0x0857AB wraps the level after 10).
- The snail at the bottom left blinks, and plays a short animation when a pair is removed
  (`fruitfamily_snail_update` 0x085621).
- **Free tiles** *(tenth pass, `fruitfamily_update_tile_free` 0x06DBA8)*: a tile on the upper
  layer is always free. A bottom-layer tile is free when no upper tile covers it and at least one
  of its four neighbours (above, below, left or right, 22 pixels away) is gone. Blocked tiles are
  drawn with another sprite (0x4F instead of 0x31). At set-up, a covered tile with the same fruit
  as the tile over it gets a new random fruit for both.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the wand *(observed)* |
| A | select a tile *(code, 0x06E12F; a highlight was seen)*; on the rocket: restart the level *(observed)*; on the magnet: remove a pair for 30 points *(code)* |
| B | use a tool, per the Denver list; no effect seen *(observed)*. The play-state input routine reads only the D-pad and A (key code 6), each with a held counter, so B is not read there *(code, `fruitfamily_play_input` 0x0856C4)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

START!! → play *(observed)*. No time display was found; level end was not reached in play. In code
the state [0x1600] is 0 level set-up, 1 START!! message, 2 play, 3 lose message (then back to the
menu), 4 level clear (next level, fade-out), 5 all-clear message (then back to the menu) *(code,
bank 2, `fruitfamily_run_state` 0x085ED1)*. The number of levels and what triggers state 3 (a time
limit?) were not traced.

## Graphics

*(observed)* A wooden frame with vines and flowers around a dark star-patterned board; a cartoon snail at the bottom left.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 241 -f 2400`, no input)* Sample starts per 300 frames: 92, 89, 92, 84, 91, 91, 105, 86;
15 distinct waves; most started: 0x13BBD9, 0x13B8D5, 0x136037. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

**A level skip that cannot run** *(code, seventh pass)*: `fruitfamily_play_frame` (0x0857AB)
first tests a sixth key counter [0x1671]; if it is set, it moves to the next level (wrapping after
10) and fades out. The play input routine only ever writes 0 to [0x1671], so the branch never
runs. *(observed)* With B, A, Up, Right, A+B and both volume keys pressed in turn (`-c 241`,
frames 300–660), `MYAC_WATCH=1671` showed only three writes, all 0. A code-only finding: nothing
on screen shows it, and no key combination reaches it. See
[Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `fruitfamily_main` | 0x085E37 | per-frame handler |
| `fruitfamily_run_state` | 0x085ED1 | switch on the state |
| `fruitfamily_level_setup` | 0x084543 | state 0: board, HUD, cursor |
| `fruitfamily_msg_start` | 0x08095C | state 1 |
| `fruitfamily_play_input` | 0x0856C4 | state 2: D-pad and A, then `fruitfamily_play_frame` |
| `fruitfamily_play_frame` | 0x0857AB | level skip on [0x1671] (never set), then wand, board, snail |
| `fruitfamily_update_wand` / `fruitfamily_move_wand` | 0x081556 / 0x0815AA | the wand; tip at [0x191E]/[0x191F] |
| `fruitfamily_select_tile` | 0x06E12F | pick tiles, remove matching pairs |
| `fruitfamily_restart_button` / `fruitfamily_magnet_button` | 0x08166F / 0x0816F0 | rocket: restart / magnet: a pair for −30 |
| `fruitfamily_build_board` / `fruitfamily_draw_board` | 0x06D7C4 / 0x06DE8F | lay out and draw the board |
| `fruitfamily_draw_score` / `fruitfamily_draw_level` | 0x080C89 / 0x080C3F | HUD |
| `fruitfamily_snail_update` | 0x085621 | the snail |
| [0x1658] / [0x1921] | RAM | tiles left / score (32-bit) |
| `fruitfamily_msg_lose_then_exit` | 0x080A44 | state 3 |
| `fruitfamily_level_clear` / `fruitfamily_msg_all_clear_then_exit` | 0x080ADA / 0x080BA2 | states 4 / 5 |
| [0x1600] | RAM | state 0–5 |
| [0x1601] | RAM | frame counter |
| [0x1602] | RAM | level, 0-based |
| [0x166C]–[0x1671] | RAM | held-key counters |
| `fruitfamily_update_tile_free` | 0x06DBA8 | free / blocked tiles (sprite 0x31 / 0x4F); set-up reroll of same-fruit stacks |

## Open questions

- Where the time limit is shown, and what leads to the lose state 3. (Answered: free tiles, see
  Rules *(code)*; the rocket restarts the level *(observed)*, the magnet removes a pair for 30 points
  *(code)*; B is not read in play *(code)*.)
