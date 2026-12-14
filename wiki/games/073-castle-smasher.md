# Castle Smasher (CASTLE SMASHER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 73 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → TABLE, entry 11 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 73` |

A catapult game: the player's catapult stands on the left and throws stones at a castle further to
the right; the view follows each stone *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), [Crazy Fighter](071-crazy-fighter.md), [Build Road](072-build-road.md), [Escape The Trap](074-escape-the-trap.md), [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), [Puzzle Connection](077-puzzle-connection.md), [Rescue Pets](078-rescue-pets.md), [Transmover](079-transmover.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 73 at 0x08E2A4 calls **`castlesmasher_main` (0x050000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 1: game logic runs every frame (60 times a second).
- The twin case 173 at 0x08E2B2 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "STAGE 1". HUD: **STONES 12** (top left), **SCORE 00000** (top right). At the start the view pans
  right to show the castle (walls, towers, red flags) and back to the catapult.
- A cross-hair marks the aim and a vertical gauge stands at the left. Holding A filled the gauge; on
  release the catapult threw a stone and STONES went down by one.
- A stone that hit the castle showed "+200" and "+300", SCORE became 00600 and STONES went from 11 to 14
  (frames 640–750), so hits seem to earn stones back *(inferred from one hit)*. A later run with A
  held for 40 frames every 200 frames repeated it: STONES went 12 → 11 at the throw (frame 648) and
  11 → 14 at frame 699, written by an unnamed routine at 0x052958 (pc 0x0529B1), which adds **3
  stones** with sfx 0x56 when one of the castle's objects is hit; SCORE [0x1603] went 0 → 1 → 3 → 6
  (hundreds) at frames 699–721. The later throws (frames 852–1 452) each cost a stone and earned
  none back *(observed with `MYAC_WATCH`)*. The fifth naming pass had found no stone regain; it
  exists, and the eighth pass found its source: a stone pile on a tower (see Rules).
- A full gauge (A held 100 frames) threw the stone past the castle.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to set the angle, A to confirm and releasing A to shoot.

## Controls

| Button | Action |
|--------|--------|
| A | hold to set the power, release to throw *(observed)* |
| Left / Right | turn the aim by 1° per step within −65°…25° (sfx 0x5D), only while no stone flies *(code, `castlesmasher_handle_input` 0x0503F9)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

### Rules

*(code, bank 4)*

- **Throw.** A held raises the power [0x1627]; on release the stone leaves the catapult with a
  velocity from the aim angle (cosine/sine) times the power / 1000, and STONES [0x1623] goes down
  by 1 (`castlesmasher_launch_stone` 0x050AB7). Gravity adds 0x1E to the vertical velocity each
  frame while the stone is in the air (`castlesmasher_apply_gravity` 0x050CC3).
- **Castle.** The stages have **7, 11, 13, 14 and 16** castle pieces: walls, towers, a gatehouse,
  roofs and, on stage 5, a low wall (`castlesmasher_build_level1` … `_level5` 0x050D50–0x050E6C;
  observed: on stage 1 the standing flag of piece 6 was set and that of piece 7 cleared by the
  level-1 builder). Roofs drop onto the piece below when it goes (`castlesmasher_drop_stacked`
  0x052630).
- **Score.** Each piece a stone hits scores 100, 200 or 300 for the stone's first, second or third
  hit (sfx 0x5B, 0x28, 0x5A), with a "+100/+200/+300" pop-up; after its third hit the stone stops
  (`castlesmasher_stone_hit` 0x0526B2, `castlesmasher_add_hit_score` 0x052F84).
- **Hit pieces** crack, sink (sfx 0x55) and then count as down (`castlesmasher_sink_pieces`
  0x051BC7, `castlesmasher_piece_sunk` 0x051D33). Flags on a cracked piece vanish and its soldiers
  fall to the ground (`castlesmasher_drop_flag` 0x052366, `castlesmasher_drop_soldier` 0x052DA1). SCORE [0x1603] counts hundreds and is drawn with two
  fixed zeros (`castlesmasher_draw_score` 0x05068F).
- **Stones back.** Stone piles sit on towers, 2 / 3 / 3 / 4 / 2 per stage. Cracking the piece
  under a pile gives +3 stones with sfx 0x56 (`castlesmasher_bonus_stones` 0x052958,
  `castlesmasher_free_piles` 0x0529EC) *(code; the +3 itself observed, see Gameplay)*.
- **Stage end.** The stage is clear when every castle piece of the stage is down
  (`castlesmasher_all_targets_down` 0x052F57 tests all 16 records, but the builders clear the
  standing flag of the ones a stage does not use) and every effect (dust, sparks, pop-ups) has
  finished (`castlesmasher_effects_finished` 0x05225A). It is game over when STONES is 0 and no
  stone is flying (`castlesmasher_check_level_end` 0x052F1D). An earlier reading of "all 16
  targets" and "once the castle pieces have stopped moving" was wrong.

STAGE 1 → pan to the castle → play *(observed)*. Stage clear and running out of stones were not
reached in play. In code each stage ends in a level-clear banner (next stage) or a game-over
banner (back to the menu), decided by two checks in `castlesmasher_check_level_end` (0x052F1D);
the stage set-up has five cases, so there appear to be **5 stages** *(code, bank 4;
`castlesmasher_load_level` 0x0500C8)*, after which a final banner leads back to the menu.

## Graphics

*(observed)* Side view of green hills, palm trees and bushes; a wooden catapult with small soldiers; stone castle walls that break into rubble.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 73 -f 2400`, no input)* Sample starts per 300 frames: 163, 136, 173, 149, 142, 151, 169, 160;
16 distinct waves; most started: 0x17A6A3, 0x18D481, 0x166309. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `castlesmasher_main` / `castlesmasher_init` | 0x050000 / 0x050059 | per-frame handler / set-up on entry (music 0x14) |
| `castlesmasher_load_level` | 0x0500C8 | state 0: background, HUD, castle by level (5-way switch) |
| `castlesmasher_level_intro` | 0x050608 | state 1: STAGE banner, then state 6 |
| `castlesmasher_pan_camera` | 0x050884 | state 6: pan to the castle and back, then play |
| `castlesmasher_state_play` / `castlesmasher_check_level_end` | 0x05033A / 0x052F1D | state 2: objects; clear or game over |
| `castlesmasher_state_level_clear` | 0x050376 | state 3: next stage or state 4 |
| `castlesmasher_state_game_complete` / `castlesmasher_state_game_over` | 0x050521 / 0x050591 | states 4 and 5 → menu |
| [0x1601] / [0x1600] | RAM | state / frames in the state |
| [0x1602] | RAM | stage |
| `castlesmasher_handle_input` | 0x0503F9 | aim, power, throw |
| `castlesmasher_launch_stone` / `castlesmasher_update_stone` | 0x050AB7 / 0x050B3E | the stone's flight and hits |
| `castlesmasher_add_hit_score` | 0x052F84 | +100/+200/+300 |
| `castlesmasher_all_targets_down` / `castlesmasher_effects_finished` | 0x052F57 / 0x05225A | the two stage-clear checks: no piece standing / no effect running |
| `castlesmasher_build_level1` … `_level5` | 0x050D50 … 0x050E6C | copy 7 / 11 / 13 / 14 / 16 piece records |
| `castlesmasher_stone_vs_pieces` / `castlesmasher_stone_rebound` | 0x05127F / 0x051ACC | stone against piece outlines; bounce |
| `castlesmasher_stone_hit` | 0x0526B2 | sfx, hit count, flags / piles / soldiers, score |
| `castlesmasher_sink_pieces` / `castlesmasher_piece_sunk` | 0x051BC7 / 0x051D33 | hit pieces sink, then are down |
| `castlesmasher_bonus_stones` / `castlesmasher_free_piles` | 0x052958 / 0x0529EC | +3 stones, sfx 0x56 / per-stage piles |
| `castlesmasher_drop_flags` / `castlesmasher_drop_soldiers` | 0x05251E / 0x052E2B | flags vanish, soldiers fall |
| `castlesmasher_draw_power_gauge` | 0x050CE5 | the vertical gauge at the left |
| [0x1603] / [0x1623] | RAM | SCORE ÷ 100 / STONES |
| [0x1626] / [0x1627] | RAM | aim angle / power |
| 0x1629 + 6 × piece | RAM | 16 castle-piece records: +0 kind (sprite set), +1/+2 x/y, +3 = 1 standing (so 0x162C + 6 × piece), +4 cracked, +5 sinking countdown |
| 0x16CD / 0x16D9 / 0x16F1 | RAM | flags / stone piles / soldiers (3-word records, −1 = none) |
| [0x160C] | RAM | pieces the current stone has hit |

## Open questions

- (Answered: the 3 stones come from cracking the piece under a stone pile; the targets are the
  castle pieces, 7 to 16 per stage; the points depend on the stone's 1st/2nd/3rd hit *(code)*.)
