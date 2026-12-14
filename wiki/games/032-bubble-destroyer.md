# Bubble Destroyer (BUBBLE DESTROYER)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 32 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → TABLE, entry 3 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 32` |

A ball-splitting game in a jungle: a girl at the bottom shoots a rope straight up, and a bouncing ball
that is hit splits into two smaller balls *(observed)*. This is the scheme of Mitchell's Pang / Buster
Bros. (1989), where harpooned balloons split into smaller ones (checked with a web search:
[Wikipedia, "Buster Bros."](https://en.wikipedia.org/wiki/Buster_Bros.)); no link between the two was
checked.

Program 0x21 is shared with 13 other games: [Homeward Journey](031-homeward-journey.md), [Hare Fighter](033-hare-fighter.md), [Balloon Shooting](036-balloon-shooting.md), [Parking Lot](046-parking-lot.md), [Dogs](047-dogs.md), [Maze Combination](048-maze-combination.md), [Precipice](049-precipice.md), [Monkeys](051-monkeys.md), [Minibee](053-minibee.md), [Rolling Box](054-rolling-box.md), [Cartoon Match](055-cartoon-match.md), [Pool Party](243-pool-party.md), [Pirate Landing](255-pirate-landing.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 2)*:

- `main` case 32 at 0x0801B3 calls **`bubbledestroyer_main` (0x066721)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x085C3C) with argument 1: game logic runs every frame (60 times a second).
- The twin case 132 at 0x0801C1 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LEVEL 1** (left), score (centre), **LIVES 5** (right). "READY", then "GO!".
- One red ball bounces across the screen. A shoots a dotted rope with an arrow head straight up from the
  girl. When it hit the red ball, the ball became two small yellow balls and the score went 0 → 100
  (scripted run, about frame 500); a second hit gave 200.
- A ball touching the girl costs a life: LIVES 5 → 4 (about frame 840) → 3 (about frame 1 700).
- *(code, bank 2)* Balls come in sizes 1 (largest) to 4 (smallest). A hit ball of size 1–3 splits
  into two of the next size, which fly apart left and right (dx −0x40 / +0x40); a size-4 ball pops
  (sfx 0x12) (`bubbledestroyer_split_bubble` 0x066315). Level 1 starts with one size-3 ball, so it
  splits once into two size-4 balls, which matches the two small yellow balls seen.
- *(code)* Each rope hit scores 100, and every 3 000 points gives an extra life, up to 9 lives (sfx
  0x17) (`bubbledestroyer_rope_hits_bubbles` 0x0663F2; the 100 per hit matches the observed
  0 → 100 → 200).
- *(code)* A ball touching the girl costs a life only when she is not already knocked down or
  blinking after a respawn (`bubbledestroyer_bubbles_hit_player` 0x066190).
- *(code)* The eight levels start with these balls (`bubbledestroyer_spawn_level_bubbles`
  0x065E4E, switch table 0x8B0E): 1: one size 3; 2: two size 3; 3: size 3 + size 2; 4: two size 3
  + one size 2; 5: two size 2; 6: two size 2 + one size 3; 7: size 1 + size 2; 8: two size 1.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) describes the same: burst all the bubbles with the rope; big bubbles leave more small ones.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | shoot the rope *(observed)* |
| B, Up, Down | no effect seen *(observed)*; B newly pressed only skips the rest of the input routine for that frame *(code, 0x06668A)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

READY → GO! → play *(observed)*. Level clear and game over were not reached in 2 000 frames.

In code *(bank 2)*: a level is cleared when none of the level's balls (table at 0x1671, 0x23 words
each, count [0x1639]) is left; the level [0x1632] then goes up, and after the eighth level a final
message ends the game: there are **8 levels** (`bubbledestroyer_check_level_clear` 0x0655EF). When
the lives [0x1634] run out the game-over message is shown and the game returns to the menu. The
message sub-state [0x1621] sequences LEVEL n → READY → GO! (0/1, 8/9, 2/3), game over (4/5) and the
final message (6/7) (`bubbledestroyer_message_state` 0x076A52).

*(code, seventh pass)* After the death animation (animation 4) a new player appears while lives
remain, otherwise the game-over message starts (`bubbledestroyer_player_anim_end` 0x06613D). A new
player blinks for 120 frames (`bubbledestroyer_player_init` 0x0654B9,
`bubbledestroyer_draw_player` 0x066032). The player routines are the same object engine as
Balloon Shooting and Hare Fighter.

## Graphics

*(observed)* Painted rain-forest background, grass strip at the bottom; small girl sprite in a blue cap; the rope is a dotted pink line.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 32 -f 2400`, no input)* Sample starts per 300 frames: 51, 56, 56, 55, 58, 54, 58, 56;
10 distinct waves; most started: 0x150DD1, 0x12C713, 0x152849. The three most started waves are the same as in [Precipice](049-precipice.md) (same program), so they probably share a tune *(inferred)*. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1) *(code)*.
- The rope starts at y 0xA4 at the player's x and its tip moves by the speed −0x12 each frame
  (upward; the unit was not checked), sound 0x10 *(code, `bubbledestroyer_fire_rope` 0x065C86)*.
- At start the game reads the settings hand-off block (marker 0x3E7, 0x378) into 0x1627 and 0x163A,
  else defaults, as Hare Fighter does *(code, `bubbledestroyer_read_settings_block` 0x065460)*;
  there is no settings screen, so the defaults apply *(inferred)*.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `bubbledestroyer_main` | 0x066721 | per-frame handler |
| `bubbledestroyer_level_reset` | 0x065FC1 | state 0: level variables and balls |
| `bubbledestroyer_read_input` | 0x066673 | Left/Right walk, A fires |
| `bubbledestroyer_update_rope` | 0x0654D8 | rope movement and drawing |
| `bubbledestroyer_check_level_clear` | 0x0655EF | level clear; final after level 8 |
| `bubbledestroyer_message_state` | 0x076A52 | state 2 messages |
| `bubbledestroyer_spawn_level_bubbles` | 0x065E4E | the level's starting balls (table 0x8B0E) |
| `bubbledestroyer_split_bubble` | 0x066315 | split into two of the next size, or pop |
| `bubbledestroyer_rope_hits_bubbles` | 0x0663F2 | rope hit: split, +100, extra life every 3 000 |
| `bubbledestroyer_bubbles_hit_player` | 0x066190 | ball touches the girl: life lost |
| `bubbledestroyer_draw_hud` | 0x0766BC | LEVEL, score, LIVES |
| `bubbledestroyer_player_init` / `bubbledestroyer_player_anim_end` | 0x0654B9 / 0x06613D | new player, 120-frame blink / respawn or game over |
| `bubbledestroyer_player_fire_key` / `bubbledestroyer_move_player` | 0x06663D / 0x0657D1 | A fires / movement |
| [0x1600] | RAM | rope out flag |
| [0x1603]/[0x1604]/[0x1607] | RAM | rope x / tip y / speed |
| [0x1620] / [0x1621] | RAM | state (1 play, 2 messages) / message sub-state |
| [0x1632] | RAM | level, 0-based (8 levels) |
| [0x1634] | RAM | lives |
| [0x1635]/[0x1636] | RAM | score |
| 0x1671 | RAM | balls, 0x23 words each |

## Open questions

- Are there items (none seen)?
