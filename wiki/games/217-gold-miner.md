# Gold Miner (GOLDMINER)

Markers used below: *(observed)* = seen in `myac220emu`; *(code)* = read from the code or RAM,
with addresses; *(inferred)* = a conclusion not checked directly.

## Overview

| | |
|---|---|
| Catalog number | 217 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | none: hidden. No list or carousel entry uses slot 217 (see [the menu's unused content](../menu/unused-content.md#five-hidden-games)) |
| Start it | `myac220emu ROM -c 217` |

A claw game in the style of the many "Gold Miner" web and Flash games, where a swinging hook
catches gold before a timer runs out (the genre was checked with a web search). Program 0x41 also
runs listed games such as Super Brick, Panda Labyrinth, Seize Jewelry, Good Fisherman and Open Gold
Box ([docs/game-list.md](../../docs/game-list.md)).

## Gameplay

*(observed)* An old miner stands at a winch at the top of the screen. Below him a hook swings back
and forth like a pendulum. Press A to shoot the hook out at its current angle. It drags back
whatever it grabs (gold nuggets of several sizes, grey rocks, diamonds), and the value is added to
the score. Heavy things come back slowly.

- Each level has a 60-count timer (one count is about 61 frames in the emulator) and a goal:
  350 on level 1 and 400 on level 2. In code the timer steps once every 30 game frames (60 frames
  at the 2-frame wait); levels 1–5 have 60 counts and levels 6–8 have 90; there are **8 levels**
  (`goldminer_level_setup` 0x075158, `goldminer_load_level_objects` 0x075026) *(code, bank 4)*.
- When the goal is reached, "LEVEL COMPLETED!" appears at once, even with time left (seen with
  400/350 and 20 counts left).
- Level 2 has larger rocks. A dynamite stick was picked up there.
- When time runs out below the goal: "TIME UP!", then a blinking "GAME OVER!", then the game
  returns to the main menu (frame 4152 in one run, 6938 in another; `bank 4 -> 0` in the log).

About 7000 frames were played in scripted runs. One aimed the hook at chosen angles from RAM; one
used random timing. No crash, freeze or graphics fault was seen.

## Controls

| Button | Action |
|--------|--------|
| A | shoot the hook *(observed)* |
| B | use dynamite. The HUD slot next to the level number reads "PRESS B" *(observed label; the effect was not confirmed)* |
| D-pad | no effect seen *(observed)* |
| Back key (port C bit 11) | pause box with resume / exit; exit returns to the main menu *(observed)* |

## Screens and modes

*(observed)* One play screen per level. Text overlays: "LEVEL COMPLETED!", "TIME UP!",
"GAME OVER!", and the pause box. No title, shop or options screen was seen. The levels seen
follow on from each other directly.

## Graphics

*(observed)*

- Top strip: a desert sky with a sand ridge. It holds the miner and winch, "LEVEL 1", the
  "PRESS B" item slot (a dashed box), and "GOAL 0000/0350".
- The rest of the screen is a brown cobblestone underground with gold nuggets, grey rocks, red
  stones and diamonds.
- The timer is a clock icon with a three-digit count at bottom left.

## Sound

Sound plays through every run *(observed: the recorded audio is never silent during play)*, so
there is probably background music *(inferred)*. Not identified.

## Unused content

None found inside the game.

## Notes for ports

- Hook angle at RAM 0x1630 *(code, found by watching RAM)*. While idle it swings between about
  35 and 155. A script that pressed A when the angle was within 3 of a chosen value hit its
  targets reliably.
- The goal check happens as soon as the score changes, not when the timer ends *(observed)*.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `goldminer_main` / `goldminer_init` | 0x07622E / 0x074F68 | per-frame handler / set-up (level 1, score 0) |
| `goldminer_play_frame` | 0x076218 | state 0: the frame below |
| `goldminer_level_setup` / `goldminer_load_level_objects` | 0x075158 / 0x075026 | timer 60 or 90, objects for level 1–8 |
| `goldminer_update_timer` | 0x075533 | − 1 every 30 game frames; 0 → TIME UP |
| `goldminer_update_hook` / `goldminer_velocity_toward` | 0x0756D8 / 0x075583 | A shoots the hook at angle [0x1630] |
| `goldminer_update_dynamite` | 0x075FDB | B, dynamite *(inferred)* |
| `goldminer_update_message` | 0x07611D | banners; next level or end of the game |
| `goldminer_draw_hud` / `goldminer_draw_score_goal` / `goldminer_draw_timer` | 0x0754F2 / 0x07529B / 0x07544D | HUD |
| `goldminer_handle_fade_request` | 0x0751D8 | fade request in [0x1600] (0x5A in, 0x5B out) |
| [0x1601] | RAM | state (0 play, 1 end) |
| [0x1602] / [0x1603] | RAM | timer / frame count 0–29 |
| [0x1604] / [0x160A] | RAM | level 1–8 / score |
| [0x1608] | RAM | message 0x64–0x68 (0x67 time up) |
| [0x1630] | RAM | hook angle |

## Open questions

- What does dynamite (B) do exactly? Does it destroy the item on the hook and need a stick in
  stock?
- What are the goals after level 2? (8 levels *(code)*; the goal digits are drawn from the level
  by `goldminer_draw_score_goal` 0x07529B, but the table was not read.)
- What is each item worth? Do the red stones and diamonds differ in value?
