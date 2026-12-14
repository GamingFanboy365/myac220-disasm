# Forest Adventure (FOREST ADVENTURE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 251 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → VENTURE, entry 14 of 21 ([docs/game-list.md](../../docs/game-list.md#mini-game--venture)) |
| Start it | `myac220emu ROM -c 251` |

A side-view jungle platform game with a white-haired gnome-like hero in a pointed hat. Program
0x11 also runs [Gather Eggs](052-gather-eggs.md), [Pair Match](043-pair-match.md),
[Brick Blaster](050-brick-blaster.md), [Paper Planes](261-paper-planes.md), Elvish Boy (catalog
250, the slot just before this one), Jumping Mary, Herculean Guy, Rally, GT Racing and Japanese
Sumo.

Code entry points *(code, bank 1)*: case 251 of the program's main switch, at 0x0C3DA9, calls
**`forestadventure_main` (0x0CB9BB)**, then the frame wait with argument 1 (call at 0x0C3DB5).

## Gameplay

*(observed)*

- "STAGE 1". HUD: **LIFE 3** with three red hearts at top left, **SCORE 0000** at top right.
- The hero starts at the left end of a grassy rock ledge above a deep jungle. Two flowers (a red
  one and a yellow one) grow on the ledge; a wooden crate and an orange round creature (a pumpkin
  face) were seen at the right edge.
- Left/Right walk; A jumps. While the hero is in the air the view scrolls up and down with him.
  The screen did not scroll sideways in the runs (the hero never went far from the left end,
  because the script walked right and left by the same amounts).
- No enemy contact, item pick-up or score change happened in 3 000 frames; LIFE stayed 3.
- With no input the hero just stood at the start.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed)* |
| B | throw a ring: B at frame 500 gave the swinging pose and a small blue ring flew forward along the ledge (ring flag [0x19C2] set at frame 505) *(observed)*. As in Elvish Boy the ring traps the enemy it touches rather than killing it *(code)*. An earlier version of this article called it "perhaps an attack" |
| Up / Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

STAGE 1 → play *(observed)*. The end of a stage, death and game over were not reached in play.

In code *(bank 1)* the rules are those of [Elvish Boy](250-elvish-boy.md): the hearts are hit
points, a life is lost when they run out or when the hero falls off the bottom of the screen, and
GAME OVER (then the menu) follows the last life. Items give an extra life, a heart, points or a
power-up (`forestadventure_pickup_items` 0x0A6E20). A cleared stage leads to the next, and a
final banner ends the game.

*(code, bank 1, fifth pass)* The ring: `forestadventure_handle_keys` (0x0C7635) starts it on B
with sfx 0x24 when none is out (`forestadventure_fire_ring` 0x0A6CD9); an enemy it touches loses
the ring and takes its trapped picture, state 3 (`forestadventure_enemy_check_ring` 0x07557F),
as in [Elvish Boy](250-elvish-boy.md#rules). There are **4 stages** of 40, 44, 73 and 75 terrain
segments (table 0xA1B4, `forestadventure_terrain_init` 0x027E17). A stage ends when the hero's map
x [0x19B9] passes 0x1E77: state 4 (stage clear) on stages 1–3, and straight to state 5 (all clear)
on stage 4.

## Graphics

*(observed)* A detailed rain-forest backdrop (tall trees, waterfalls of foliage, ferns in the
foreground), floating grass-topped rock ledges, and a large hero sprite. Gold HUD lettering with
green digits.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 135–175 sample starts per 500 frames during play. With
the emulator build that fixes the song-loop timing, a 2 700-frame run with no input started 66–100
samples per 300 frames from start to end, with no gap *(observed)*. Earlier builds stopped all
sound partway through this game (an emulator bug, since fixed).

## Unused content

None found.

## Notes for ports

- Frame wait argument 1 *(code)*.

### Code map

*(code, bank 1; the platform engine of Elvish Boy, player record 0x1E words lower)*

| Routine or RAM | Address | Role |
|---|---|---|
| `forestadventure_main` / `forestadventure_init` | 0x0CB9BB / 0x0CB9EB | per-frame handler / set-up on entry |
| `forestadventure_run_state` | 0x0CBA57 | state switch (table 0xA1BC) |
| `forestadventure_setup_level` / `forestadventure_level_intro` | 0x027D4C / 0x05FA43 | states 0 and 1 (STAGE banner) |
| `forestadventure_read_keys` / `forestadventure_player_update` | 0x0C7526 / 0x0A5CE9 | state 2: keys, movement |
| `forestadventure_player_land` / `forestadventure_player_dying` | 0x0A5FC1 / 0x0A600C | no hearts → dying → life lost |
| `forestadventure_check_fall` | 0x0A6392 | fell off (Y > 0x12B): life lost |
| `forestadventure_pickup_items` | 0x0A6E20 | extra life, heart, points, power-up |
| `forestadventure_game_over_exit` / `_level_clear` / `_all_clear_exit` | 0x05FAB6 / 0x05FB31 / 0x05FBB5 | states 3, 4, 5 |
| `forestadventure_handle_keys` | 0x0C7635 | walk, scroll, terrain segments, stage end; A jump, B ring |
| `forestadventure_fire_ring` / `forestadventure_ring_update` | 0x0A6CD9 / 0x05FC23 | the ring shot |
| `forestadventure_enemy_check_ring` | 0x07557F | ring hit → enemy trapped (state 3) |
| `forestadventure_terrain_init` | 0x027E17 | segment count by stage (table 0xA1B4) |
| [0x1600] / [0x1602] | RAM | state 0–5 / stage (4 stages) |
| [0x19B9] | RAM | hero map x |
| 0x19C2–0x19CB | RAM | ring record |
| [0x19AF] | RAM | player action (5 dying, 6 respawn) |
| [0x19B4] / [0x19B5] / [0x19B6] | RAM | lives / hearts / score (max 9 999) |
| [0x19B7] / [0x19B8] | RAM | screen X / Y |

## Open questions

- The enemies and what the flowers are (items?). (Answered: B throws the trapping ring; 4 stages
  of 40–75 terrain segments, each ending at map x 0x1E77 *(code)*.)
