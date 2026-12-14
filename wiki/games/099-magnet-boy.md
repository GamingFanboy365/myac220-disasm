# Magnet Boy (MAGNET BOY)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 99 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → RELAX, entry 12 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 99` |

A platform game inside a castle: a small yellow spiky-haired character moves among stone blocks
and spinning coins. How the "magnet" works was not found. Program 0x13 also runs
[Soda Pop](088-soda-pop.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md),
[Color Bead Loops](087-color-bead-loops.md) and other Mini Games.

Code entry points *(code, bank 1)*: case 99 of the program's main switch, at 0x0C3D77, calls
**`magnetboy_main` (0x0CBE18)**, then the frame wait with argument 2 (call at 0x0C3D83).

## Gameplay

*(observed)*

- HUD: the character's head with **× 5** (lives) at top left and **SCORE 0000** at top right.
- The level is a castle interior: a dark blue brick wall with shields, rows of grey-blue and gold
  blocks (some with green edges) forming ledges, a large pink stone floor, a column of gold blocks
  going down through the floor, and spinning gold coins on both sides.
- The character stands on a ledge in the middle. In the scripted run it moved up and down a few
  blocks (the view scrolls vertically with it) and left and right a little, but always came back
  to about the same place. No coin was taken (SCORE 0000) and no life was lost.
- With no input nothing changed.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move *(observed, small steps)* |
| A | jump: a new press on the ground starts it with sound 0x25 *(code, `magnetboy_player_update` 0x0545DE; ninth pass)* |
| Up | used only by the magnet, with Left, Right and A *(code, `magnetboy_magnet_update` 0x055219)*; what the magnet does on screen was not seen |
| B, Down | not determined |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play only *(observed)*; no level banner, clear or game-over screen was seen. The code has all of
them: level set-up, a level banner (state 1), play, a lose banner that leaves to the menu, a
level-clear banner that moves to the next level, and a final banner *(code, bank 1,
`magnetboy_run_state` 0x0CBEAB)*; the number of levels was not read.

## Graphics

*(observed)* Small-tile pixel art: pink stone blocks with darker speckles, gold blocks with green
outlines, iron girders at the top, and a chunky HUD font in pink and blue.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 70–115 sample starts per 500 frames through the
3 000-frame runs.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 1; the six-state level frame shared with Elvish Boy, Forest Adventure, Highway Racing
and Paper Planes)*

| Routine or RAM | Address | Role |
|---|---|---|
| `magnetboy_main` / `magnetboy_init` | 0x0CBE18 / 0x0CBE46 | per-frame handler / set-up on entry |
| `magnetboy_run_state` | 0x0CBEAB | state switch (table 0xF161) |
| `magnetboy_setup_level` | 0x0BEC38 | state 0: builds the level |
| `magnetboy_level_intro` | 0x096FC6 | state 1: level banner |
| `magnetboy_read_keys` | 0x0CACE6 | state 2: D-pad and buttons |
| `magnetboy_game_over_exit` | 0x09705E | state 3: lose banner → menu |
| `magnetboy_level_clear` / `magnetboy_all_clear_exit` | 0x0970F6 / 0x09716B | states 4 and 5 |
| [0x1600] / [0x1602] | RAM | state 0–5 / level |
| `magnetboy_player_update` | 0x0545DE | walk, A jump, magnet, ground, coins, hazards, exit |
| `magnetboy_magnet_update` | 0x055219 | magnet flags from Up, Left, Right, A |
| `magnetboy_check_tile_hazards` / `magnetboy_lose_life` | 0x0569CD / 0x05681B | tile kind 5 hurts / sound 0x18, lives − 1, retry or game over |
| [0x16A2] / [0x16A3] | RAM | lives (5) / score |

## Open questions

- *(Ninth pass, code.)* Lives start at 5 (`magnetboy_draw_lives` 0x054296 shows the head × 5);
  tile kind 5 is the hazard (`magnetboy_check_tile_hazards` 0x0569CD); a coin plays sound 0x2C
  when taken (0x056724); losing a life plays sound 0x18 and restarts the level, or ends the game
  with none left (`magnetboy_lose_life` 0x05681B).
- The core mechanic (what the magnet attracts or repels, and which blocks are magnetic), the goal
  of a level, and what the gold column is.
