# Water Rescue (WATER RESCUE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 273 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → VENTURE, entry 17 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 273` |

A catching game: a cruise ship is on fire, passengers jump from its windows, and the player moves
a row of lifeboats to catch them. The basic idea (catching people who jump from a burning
building) is also that of Nintendo's 1980 Game & Watch "Fire" (checked with a web search:
[Super Mario Wiki, "Fire (Game & Watch)"](https://www.mariowiki.com/Fire_%28Game_%26_Watch%29));
no link between the two was checked. Program 0x31 also runs [Cafeteria](270-cafeteria.md),
[Heroboy](276-heroboy.md), [IQ Cow](271-iq-cow.md), [Throw the Coins](285-throw-the-coins.md) and
other Mini Games.

Code entry points *(code, bank 3)*: case 273 of the program's main switch, at 0x0B3B9F, calls
**`waterrescue_main` (0x0B0000)**, then the frame wait with argument 2 (call at 0x0B3BA8).

## Gameplay

*(observed)*

- HUD: a heart with **× 8** at top left, **SCORE: 000** at top right; coloured stars and a red
  flag decorate the night sky.
- A large white and red ship with three decks of windows fills the upper half. Flames appear in
  more and more windows, and passengers (men with orange hair, women in pink) appear at the
  windows, wave, and then jump.
- Three wooden lifeboats float side by side in the water below and move together as one row.
- A jumper landing in a boat scores 1 (SCORE rose to 004 in the scripted run). A jumper who
  misses falls into the sea with a splash and the heart count drops by one (8 → 4 in 3 000
  frames).
- The sample trace of a run with no input was almost identical to the scripted run's (1 027 against
  1 028 sample starts). The code does give catches and misses their own sounds, sfx 0x08 for a
  catch and sfx 0x12 with the splash for a miss (`waterrescue_jumper_caught` 0x0AAC35,
  `waterrescue_jumper_missed` 0x0AAB9B) *(code)*, so the near-equal counts only show that these few
  effects are lost among the music's sample starts *(inferred)*.
- Game over (hearts at 0) was not reached in play.
- *(code, bank 3, read for this article)* Each rescue adds 1 to the score and to a per-level
  count; when the count reaches the level's goal (table 0x9D1B) the level is cleared (0x0AAD51).
  Each miss takes a heart; at 0 hearts state 4 shows a banner and the game returns to the menu
  (0x0AAC1B, `waterrescue_state_game_over` 0x0B0683). The hearts are reset to 8 at the start of
  every level. The level-clear state compares the level with 6 (0x0B05CC), so there appear to be
  **6 levels**, after which a final banner shows and the game leaves to the menu.

*(code, bank 3, tenth pass)*

- A new passenger appears every 0x50 frames and a new fire every 0x28 frames at random free
  windows (`waterrescue_spawn_passenger` 0x0B348B, `waterrescue_spawn_fire` 0x0B3508). A fire
  burns out after 0x1E0 frames (`waterrescue_update_fires` 0x0AA8C7). A passenger waves for 0x3B
  steps of 8 frames and then jumps, but only if nobody else is falling
  (`waterrescue_update_passengers` 0x0AA9DE). None of these rates depends on the level in these
  routines.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the row of lifeboats *(observed)* |
| A, B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Only the play screen was seen in play. In code state 0 does draw a level-number banner (table
0x52 with the level, `waterrescue_load_level` 0x0B01FC) before play; it was not noticed in the
emulator *(code; why it was not seen was not checked)*.

## Graphics

*(observed)* A dark blue night sky with big coloured stars, the detailed ship in white, yellow,
red and green with small fire sprites in the windows, and a bright blue sea with the three
striped lifeboats.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 170–200 sample starts per 500 frames. The sample trace
of a run with no input was almost identical to the scripted run's; catches (sfx 0x08) and misses
(sfx 0x12) do have their own effects *(code)*. With the emulator build that fixes the song-loop timing, a
2 700-frame run with no input started 96–125 samples per 300 frames from start to end, with no gap
*(observed)*. Earlier builds stopped all sound partway through this game (an emulator bug, since
fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `waterrescue_main` / `waterrescue_init` | 0x0B0000 / 0x0B004B | per-frame handler / set-up on entry |
| `waterrescue_load_level` | 0x0B01FC | state 0: hearts = 8, layout, HUD, level-number banner |
| `waterrescue_state_start` | 0x0B0394 | state 1: lifeboat start positions by level |
| `waterrescue_state_play` | 0x0B0409 | state 2: per-frame updates |
| `waterrescue_jumper_caught` / `waterrescue_jumper_missed` | 0x0AAC35 / 0x0AAB9B | sfx 0x08, score + 1 and level count (goal check at 0x0AAD51) / splash, sfx 0x12, heart − 1, 0 → state 4 (at 0x0AAC1B) |
| `waterrescue_move_boats` / `waterrescue_draw_boats` | 0x0B0715 / 0x0AA7C0 | Left/Right move the boat row [0x1605] (0x1E–0x13F) |
| `waterrescue_draw_hearts` / `waterrescue_draw_score` | 0x0AADF5 / 0x0AAE60 | HUD |
| `waterrescue_state_level_clear` | 0x0B0555 | state 3: next level; after level 6 final banner → menu |
| `waterrescue_state_game_over` | 0x0B0683 | state 4: GAME OVER → menu |
| [0x1601] | RAM | state 0–4 |
| [0x1605] | RAM | boat row x |
| [0x1602] / [0x1603] / [0x1604] | RAM | score / level (1-based) / hearts (8) |
| [0x1685] | RAM | rescues this level (goal: table 0x9D1B by level) |
| `waterrescue_spawn_passenger` / `waterrescue_spawn_fire` | 0x0B348B / 0x0B3508 | a passenger every 0x50 frames / a fire every 0x28 |
| `waterrescue_update_fires` / `waterrescue_update_passengers` | 0x0AA8C7 / 0x0AA9DE | fires burn out / passengers wave, then jump one at a time |

## Open questions

- Does anything else make the jumping faster at higher levels? The spawn, burn and wave timers
  do not depend on the level *(code)*. Are the stars in the sky bonuses? (0 hearts ends the
  game *(code)*.)
