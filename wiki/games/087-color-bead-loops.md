# Color Bead Loops (COLOR BEAD LOOPS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 87 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 11 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 87` |

A marble-chain shooter: a chain of coloured beads winds along a spiral track towards a hole, and a
stone fish in the middle shoots beads into the chain to make groups of three or more of a colour
disappear. This is the mechanic of PopCap's Zuma (checked with a web search:
[Wikipedia, "Zuma (video game)"](https://en.wikipedia.org/wiki/Zuma_(video_game))); no link
between the two was checked. [Color Stone Loops](442-color-stone-loops.md) (program 0x52, bank 5)
has a similar name; whether they share anything was not checked. Program 0x13 also runs
[Soda Pop](088-soda-pop.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md),
[Magnet Boy](099-magnet-boy.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 87 of the program's main switch, at 0x0C3C85, calls
**`colorbeadloops_main` (0x0B2E8C)**, then the frame wait with argument 2 (call at 0x0C3C8E).

## Gameplay

*(observed)*

- "LEVEL 1", then "GO!". HUD on stone tablets at the left: **SCORE 0**, **LIVES 4**, **LEVEL 1**,
  and a heart.
- The track is a groove spiralling in from the top right to a dark hole near the centre. A chain of
  red, purple, yellow and green beads rolls in along it. A few beads carry symbols (a "T", an
  arrow), probably special beads *(inferred)*.
- The pink stone fish in the middle turns to aim and holds the next bead in its mouth (and shows
  the one after on its back *(inferred)*). Shots that made groups scored **+30** and **+50**
  (shown at the spot; SCORE 0 → 390 in 3 000 frames).
- LIVES stayed 4 in 3 000 frames: the chain did not reach the hole. With no input the chain was
  close to the hole at frame 3 000 (it filled almost the whole spiral), so the chain is slow: about
  50 seconds to cross the track *(observed)*.

### Rules

*(code, bank 1, sixth pass)*

- **16 levels on four tracks.** `colorbeadloops_level_setup` (0x0B2454) switches on the level
  [0x1631] 1–16: per level the palette, the number of colours (4–7), the feed rate, the number of
  beads, and one of four track set-ups (0x0B208B–0x0B2283: background, fish and hole positions,
  path length and path). The screen header in the symbol file calls them four tracks of four levels.
  After level 16 the clear sequence returns to the menu (`colorbeadloops_level_clear_sequence`
  0x0B2923).
- **The chain.** At the LEVEL banner 30 beads are fed in fast (every 4 frames), then GO! and play
  at chain speed 1 (`colorbeadloops_intro_feed` 0x0B2D4C, `colorbeadloops_go_banner` 0x0B2C06). New
  beads keep coming at the back while the level's count lasts; colours come in runs of 1–4 of the
  same colour (`colorbeadloops_pick_feed_colour` 0x0B2A03). **Every 35th bead is a special one**
  (`colorbeadloops_feed_bead` 0x0B2A76); special beads remove their group by their own test
  (`colorbeadloops_match_special` 0x07B65D; their exact effect is *(inferred)*). *(Tenth pass,
  code.)* Every 35th fed bead is of kind 2 or 3. Removing a group that holds a kind-2 bead shows
  an **aiming guide** for 300 frames: 6 dots along the path a shot would take
  (`colorbeadloops_draw_aim_guide` 0x0B309B, drawn by `colorbeadloops_aim_update` 0x0B3375). What
  kind 3 does was not followed. A shot passes straight through a group of 3 or more that is about
  to be removed (`colorbeadloops_hit_bead_usable` 0x0B3501).
- **Shooting.** A fires the bead in the fish's mouth along one of 72 aim directions, 5 degrees
  apart (`colorbeadloops_fire` 0x0B32C3). The next bead is the colour of a random bead in the chain
  once there are more than 5, else a random colour (`colorbeadloops_pick_next_bead` 0x0B3003). A
  shot that hits the chain is inserted next to the bead it hit; three or more of one colour
  touching are removed (`colorbeadloops_match_remove` 0x07B905). The gap then closes from behind,
  and if the colours meeting there match the test runs again: a chain reaction
  (`colorbeadloops_chain_close_gap` 0x07C891). A shot that leaves the screen is lost.
- **Score.** Points are shown as "+nn" at the spot; **every 5000 points gives a life**, sfx 0x14
  (`colorbeadloops_add_score` 0x07B0E5).
- **Danger.** The hole's picture follows the distance of the chain's head to the end; within 150
  steps a warning sound 0x7D plays (`colorbeadloops_danger_update` 0x0B2754). When the head
  reaches the hole the whole chain runs into it, one life is lost and the level restarts, or the
  game is over at no lives (`colorbeadloops_chain_sink` 0x07BFAF, `colorbeadloops_game_over_sequence`
  0x0B2B8C). The level is won when the chain is empty.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | turn the fish, 5 degrees a step *(observed; code)* |
| A | shoot the bead *(observed)* |
| B | nothing *(observed: runs with and without B presses, idle or shooting, gave the same picture in every frame checked; code: the play routines never read B)*. An earlier version of this article guessed that B swaps the current and next bead |
| Up / Down | nothing in play *(observed: holding either left the aim [0x1603] unchanged)*. They are read only in an aiming mode the game never switches on (see Unused content) |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

LEVEL 1 → GO! → play *(observed)*. Level clear and losing a life were not reached. In code the
screen state [0x1600] is 0 entry, 1 play, 2 chain falling into the hole, 3 restart or next level,
4 game over; the play phase [0x1633] is 0 LEVEL banner and fast feed, 1 GO!, 2 play.

## Graphics

*(observed)* A cracked stone floor with a carved spiral groove and a vine-wrapped stone border,
glossy beads, and a pink fish statue in the centre.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sample starts all through the scripted run.

## Unused content

**A second aiming mode with Up and Down.** `colorbeadloops_aim_update` (0x0B3375) reads Left and
Right while [0x1625] is 0. While [0x1625] is 1 it instead turns the fish by quadrant: each of the
four directions turns the aim [0x1603] only inside its own range of directions (for example Up
moves it toward 0x13, Down back from 0x48 toward 0x37) *(code)*. The only store to [0x1625] is
the 0 written at 0x0B2428 during set-up, so the shipped game always uses Left/Right
*(code; observed: Up or Down held left [0x1603] unchanged)*. With `MYAC_POKE="1625=1@350-900"`
and `-c 87`, Up held from frame 400 moved the aim 1 → 0x13, Down 1 → 0x48 → 0x37 and Left
1 → 0x25, and the fish turned on screen *(observed)*. It looks like a D-pad scheme that was
dropped for the simpler turn left / turn right *(inferred)*. Listed in
[unused-content-games.md](../unused-content-games.md#color-bead-loops-an-unused-up-down-aiming-mode-bank-1).

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 1)* `colorbeadloops_main` (0x0B2E8C) is the per-frame handler;
`colorbeadloops_init` (0x0B232E) runs on entry (set-up routine 0x0B201A, 23 RAM words);
`colorbeadloops_draw_number` (0x07AF2E) draws the numbers.

| Routine or RAM | Address | Role |
|---|---|---|
| `colorbeadloops_level_setup` | 0x0B2454 | level 1–16: colours, feed, track |
| `colorbeadloops_setup_track1`–`4` | 0x0B208B / 0x0B2133 / 0x0B21DB / 0x0B2283 | the four tracks |
| `colorbeadloops_load_aim_table` | 0x0B201A | 72 bead offsets in the fish's mouth |
| `colorbeadloops_level_banner` / `_go_banner` / `_intro_feed` | 0x0B2CA1 / 0x0B2C06 / 0x0B2D4C | phases 0–1 |
| `colorbeadloops_aim_update` / `colorbeadloops_fire` | 0x0B3375 / 0x0B32C3 | aim and shot |
| `colorbeadloops_shot_update` / `_shot_hit_test` / `_shot_start_insert` | 0x0B3E71 / 0x0B367C / 0x0B3999 | the flying shot |
| `colorbeadloops_insert_shot_bead` | 0x07BCD9 | the shot joins the chain |
| `colorbeadloops_match_remove` / `_match_special` | 0x07B905 / 0x07B65D | three or more removed |
| `colorbeadloops_chain_update` / `_chain_advance` / `_chain_close_gap` | 0x0B2DA6 / 0x07C0FC / 0x07C891 | chain movement, chain reactions |
| `colorbeadloops_feed_bead` / `_feed_update` | 0x0B2A76 / 0x0B2E0C | new beads; every 35th special |
| `colorbeadloops_draw_aim_guide` / `colorbeadloops_hit_bead_usable` | 0x0B309B / 0x0B3501 | 6-dot aiming guide after a kind-2 special / shots pass through a group about to go |
| `colorbeadloops_add_score` | 0x07B0E5 | points; a life every 5000 |
| `colorbeadloops_danger_update` | 0x0B2754 | hole picture, warning within 150 steps |
| `colorbeadloops_chain_sink` / `_game_over_sequence` / `_level_clear_sequence` | 0x07BFAF / 0x0B2B8C / 0x0B2923 | life lost / game over / level won |
| [0x1631] / [0x1632] | RAM | level 1–16 / lives |
| [0x1603] | RAM | aim 1–72 |
| [0x1625] | RAM | aiming mode (always 0; 1 = unused Up/Down mode) |
| 0x165E | RAM | bead records (7 words); chain head [0x218F] |

## Open questions

- What the kind-3 special bead does, which symbol ("T" or arrow) is which kind, and the points per group. (Answered: a kind-2 special shows a 6-dot aiming guide for 300 frames *(code)*.)
- (Answered: 16 levels on four tracks; a life every 5000 points; B does nothing *(code, observed)*.)
