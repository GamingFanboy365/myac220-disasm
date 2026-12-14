# Minibee (MINIBEE)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 53 |
| Program ID | 0x21 |
| Flash bank | 2 |
| Menu path | Mini Game → RELAX, entry 7 of 25 ([docs/game-list.md](../../docs/game-list.md#mini-game--relax)) |
| Start it | `myac220emu ROM -c 53` |

A fixed shooter with insects: a formation of bees and ants hangs at the top, some break off and
dive, and the player's character at the bottom shoots upwards. The pattern (a formation whose
members dive at the player) is the one of Namco's Galaxian (checked with a web search:
[Wikipedia, "Galaxian"](https://en.wikipedia.org/wiki/Galaxian)); no link between the two was
checked. Program 0x21 also runs [Homeward Journey](031-homeward-journey.md),
[Cartoon Match](055-cartoon-match.md), [Pirate Landing](255-pirate-landing.md) and other Mini
Games.

Code entry points *(code, bank 2)*: case 53 of the program's main switch, at 0x080266, calls
**`minibee_main` (0x03B827)**, then the frame wait with argument 2 (call at 0x08026F).

## Gameplay

*(observed)*

- HUD: **LEVEL 01** at top left, **SCORE** at top right, and a lives icon with **× 3** at bottom
  left.
- The formation: a top row of purple bees and two rows of orange-and-blue ants with wings, ten
  across at the start.
- The player is a small character with a big blue helmet (or shell) riding on a yellow board,
  moving along the ground at the bottom. It fires upward; each enemy hit gave **50** points.
- Enemies break away and fly down at the player; enemies and the formation drop small green and
  yellow shots.
- Letter capsules fall from hit enemies: "B" and "P" were seen (power-ups *(inferred)*). Once
  the player was seen with a green shell instead of blue (frame 2 250), perhaps after a pick-up
  *(not determined)*.
- Getting hit costs one life (× 3 → × 2 → × 1 in the scripted run). Game over was not reached in
  3 000 frames *(observed)*. In code the game-over message comes when the lives [0x160B] drop below
  0, so × 0 is still a playable life *(code, bank 2, `minibee_check_game_over` 0x03B5A2)*.
- Every 3 000 points give an extra life (sound 0x13), up to 9 *(code, `minibee_add_score`
  0x03984A)*.
- A level is cleared when no live enemy is left in the 60-entry enemy table; there are **4
  levels**, after which a final message returns to the menu *(code, `minibee_check_level_clear`
  0x039997, `minibee_msg_clear_wait` 0x03880C)*.

### Rules *(code, bank 2, eighth pass)*

- **Waves.** Each level has its own wave script (0x9897, 0x98ED, 0x9957, 0x99AD for levels 1–4;
  `minibee_level_wave_table` 0x03B442). It places enemies on a grid (x = 35 + 27 × column,
  y = 50 + 27 × row) and, as its last wave, a **big enemy** that enters from the right
  (x 0x26C) with 20 + 5 × level hits (sfx 0x23) (`minibee_spawn_next_wave` 0x039499).
- **Points.** An enemy scores 50 and the big enemy 500 (`minibee_shot_hit_enemies` 0x03AC0E).
  Diving does not change the points.
- **Formation.** Every 60 frames the formation moves 8 px down, as long as its lowest enemy is at
  y 0x95 or above (`minibee_formation_descend` 0x03B6F3). When an enemy's attack timer runs out it
  dives with a chance of 20 + 8 × level in 100 (level counted from 0), and the timer restarts at
  80 + a random 0–99 frames (`minibee_enemy_maybe_dive` 0x0398AC).
- **Items.** A hit enemy drops an item when fewer than 3 are out and a random 0–99 is at least
  60 + 10 × the items out; the two kinds are equally likely (`minibee_maybe_drop_item` 0x039F48).
  One gives a **piercing shot**, which flies on through enemies until it leaves the top of the
  screen; the other gives one **five-shot spread** (five shots 15 px apart), after which the weapon
  is back to the single shot (`minibee_update_items` 0x03A375, `minibee_spawn_player_shot`
  0x039CFF; sfx 0x17 on pick-up). Which kind is the "B" and which the "P" capsule was not
  matched.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move *(observed)* |
| A | fire *(observed)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | pause box with resume / exit; exit returns to the main menu (frame 1 078) *(observed)* |

## Screens and modes

Play only *(observed)*; no level banner was seen at the start. Level clear and game over were not
reached. The code does show a level banner for 60 frames at each level start (message sub-state
[0x1601] 0/1); it may have been missed in the frames taken. The state [0x1600] is 0 level set-up,
1 play, 2 messages (sub-state 0/1 level banner, 2/3 level clear, 4/5 game over, 6/7 final) *(code,
`minibee_message_state` 0x038953)*.

## Graphics

*(observed)* A daytime jungle (large leaves and grass in the foreground, blue sky with clouds);
cartoon insect sprites; pink and purple HUD lettering.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* About 160–180 sample starts per 500 frames through the run,
21–22 distinct waves.

## Unused content

None found.

## Notes for ports

- Frame wait argument 2 *(code)*.
- A fires only when the fire delay [0x1614] is 0; each shot sets it to 15 frames *(code,
  `minibee_player_fire` 0x03B71F)*. The player's x is clamped to 10..0x136.

### Code map

*(code, bank 2)*

| Routine or RAM | Address | Role |
|---|---|---|
| `minibee_main` | 0x03B827 | per-frame handler |
| `minibee_level_reset` / `minibee_level_setup_screen` | 0x03B498 / 0x03B54C | state 0 |
| `minibee_read_input` | 0x03B748 | A fires, Left/Right move |
| `minibee_update_enemies` / `minibee_update_enemy_shots` | 0x03A65B / 0x03B2BA | enemy flight, shots |
| `minibee_add_score` | 0x03984A | score, extra life every 3 000 |
| `minibee_check_level_clear` / `minibee_check_game_over` | 0x039997 / 0x03B5A2 | level end tests |
| `minibee_message_state` | 0x038953 | state 2 messages |
| `minibee_level_wave_table` / `minibee_spawn_next_wave` | 0x03B442 / 0x039499 | wave script per level; enemies and the big enemy |
| `minibee_shot_hit_enemies` | 0x03AC0E | hits; 50 / 500 points |
| `minibee_formation_descend` / `minibee_enemy_maybe_dive` | 0x03B6F3 / 0x0398AC | 8 px down every 60 frames / dive chance |
| `minibee_maybe_drop_item` / `minibee_update_items` / `minibee_spawn_player_shot` | 0x039F48 / 0x03A375 / 0x039CFF | item drops, pick-ups, weapon 0–2 |
| [0x1610] / [0x1616] | RAM | weapon (0 single, 1 piercing, 2 spread) / big enemy state |
| [0x1600] / [0x1601] | RAM | state / message sub-state |
| [0x1609] | RAM | level, 0-based (4 levels) |
| [0x160B] | RAM | lives (max 9) |
| [0x160D]/[0x160E] | RAM | score (32 bits) |
| [0x1614] | RAM | fire delay |
| 0x1624 | RAM | player object |
| 0x1A84 / 0x173C | RAM | 60 enemies / 10 enemy shots, 14 words each |

## Open questions

- Which capsule letter goes with which weapon. (Answered: the two items give a piercing shot and
  a five-shot spread; diving enemies score the usual 50; there are 4 levels *(code)*.)
