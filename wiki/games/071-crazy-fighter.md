# Crazy Fighter

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 71 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Mini Game → ACTION, entry 6 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 71` |

A vertically scrolling shoot-'em-up: a blue jet flies up over a city of streets and rooftops and
fights helicopters, armoured diamond-shaped craft and tanks *(observed)*.

Program 0x42 is shared with 10 other games: [Swim](024-swim.md), [Balloon Boy](070-balloon-boy.md), Build Road, Castle Smasher, Escape The Trap, [Jumping Boy](075-jumping-boy.md), [Motorboat](076-motorboat.md), Puzzle Connection, [Rescue Pets](078-rescue-pets.md), Transmover. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 71 at 0x08E275 calls **`crazyfighter_main` (0x092C30)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 171 at 0x08E286 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD at the bottom: on the left two counters with icons, **03** and **04**, and a
  short blue bar; on the right **SCORE** with a five-digit value.
- The jet fires upwards. Enemies come in waves and fire red shots. *(code, eleventh pass)* Each of
  the four stages has its own enemy wave script, chosen by `crazyfighter_set_wave_table`
  (0x07E289) and read by `crazyfighter_stage_script` (0x07DFDC).
- The score rose in steps of 3 and 5 (3, 6, 9, 14, 17, 22 … 91 by frame 2600).
- Pressing B set off large explosions all over the screen at frames 1700–1900, and the first
  counter fell from 03 to 02 to 01: B is a smart bomb and that counter is the bomb stock.
- The second counter (with the jet icon) fell from 04 to 03 at about frame 1700: lives.
- No boss, level end or game over was seen in 2 700 frames.
- *(code, bank 4)* The blue bar is the **health** (58 points, drawn as 18 pieces;
  `crazyfighter_draw_health` 0x08C913). When it runs out the jet goes down and a life is lost; the
  next jet starts with full health, and losing the last life gives GAME OVER and the menu. The
  game starts with **5 lives** (the HUD showed 04, so the counter probably shows the spare jets
  *(inferred)*); an extra life comes every 2 000 points, up to 10. Each of the **4 stages** ends
  with a boss; a boss touch costs 10 health. After the fourth boss an all-clear sign shows and the
  game returns to the menu.

### Rules

*(code, bank 4)*

- **Firing:** A is read as held (`crazyfighter_fire` 0x079C38): while it is down and the shot delay
  [0x1650] has run out, the jet fires, so holding A fires repeatedly with a cooldown. Not while a
  bomb runs.
- **Two weapons**, each with a **shot level 0–4** [0x164A]: weapon 0 fires a spread whose number
  of shots grows with the level (sfx 0x48) (`crazyfighter_fire_weapon0` 0x0796ED); weapon 1 fires
  one fast shot (y speed −0x21C) by the level (sfx 0x49) (`crazyfighter_fire_weapon1` 0x0797F9). At
  most **12 of the jet's shots** are in flight (`crazyfighter_update_shots` 0x08189E).
- **Missiles:** while A is held and the missile count [0x164C] is above 0, the jet also launches
  side missiles when their cool-down [0x1B7E] has run out (not during a bomb;
  `crazyfighter_fire_missiles` 0x079C87): one missile, or two at −6/+6 with [0x164C] = 2, of one of
  two types [0x164B]. A missile steers towards the boss or an enemy and does 0x12 damage to an
  enemy (`crazyfighter_missile_hit` 0x081A07).
- **Items** (up to 5 at once) drop from enemies (each enemy can carry one, [+0x17]) and also from
  the jet when it goes down (`crazyfighter_drop_item` 0x07E1E7, called by the enemy update and by
  `crazyfighter_check_health`). By kind they move differently: kind 1 bounces round the screen and
  is gone after 600 frames, kind 2 bounces and is gone after 360, kind 3 falls 2 pixels a frame,
  kind 4 rises for 15 frames (0x079FE9–0x07A2F2). Picking one up raises the shot level (by at most
  2 in that routine) or changes the weapon, or scores (`crazyfighter_player_pickup` 0x079DAD;
  which kind does what is *inferred*).
- **Enemies** come in eight kinds (table 0xBD1E, set-up routines 0x036D7D–0x0371F5); an enemy
  that is still around after 4 000 frames is removed (`crazyfighter_update_enemy` 0x038B7F):

  | Kind | Sprite | Health | Score |
  |---|---|---|---|
  | 0 | 0x6C | 10 | 3 |
  | 1 | 0x8E | 16 | 5 |
  | 2 | 0xB0 | 10 | 3 |
  | 3 | 0xB3 | 48 | 5 |
  | 4 | 0xB6 | 64 | 10 |
  | 5 | 0xB9 | 78 | 15 |
  | 6 | 0x6C | 10 | not set by its set-up |
  | 7 | 0x124 | 20 | 4 |

  The observed score steps of 3 and 5 are kinds 0–3. Bosses also launch craft of kinds 2 and 6
  with their own health (0x053BCA–0x053F12).
- **Bosses**, one per stage (`crazyfighter_boss0_setup` … `_boss3_setup` 0x0540D0–0x0541B3), each
  with a health bar at the top:

  | Stage | Health | Score |
  |---|---|---|
  | 1 | 240 | 200 |
  | 2 | 320 | 320 |
  | 3 | 400 | 440 |
  | 4 | 480 | 560 |

  A beaten boss kills every enemy on screen and clears the enemy shots
  (`crazyfighter_boss_check_defeated` 0x0535CC).
- **Bombs:** a new game starts with **3 bombs** ([0x1656]; `crazyfighter_new_game` 0x08E4EF),
  which matches the observed 03.
- **Bomb = shield:** B pressed with bombs left queues sfx 0x4A, starts the bomb at the jet, sets
  the protection timer [0x1653] to 0x60 and the not-hurt flags [0x1654]/[0x1655], and takes one
  bomb (`crazyfighter_bomb` 0x079CBC). The timer counts down every other game frame
  (`crazyfighter_player_timers` 0x079D33), so the shield lasts about 192 game frames, about 6 s
  *(inferred from the code)*. While the bomb runs, rings of explosions spread from it every third
  frame and hit the enemies inside (`crazyfighter_update_bomb` 0x0821E5). The bomb also removes
  every enemy shot (`crazyfighter_clear_enemy_shots` 0x08D0A5), no enemy or boss fires while it
  runs ([0x1B88]), ordinary enemies it reaches lose all their health (0x034734) and a boss loses
  16 health a hit (`crazyfighter_boss_bombed` 0x0347C3). This answers the Denver overview's
  "protect".
- **Respawn:** a new jet enters (state 0), and after 4 frames flies in with the protection timer at
  60, so it starts shielded; it moves up 2 pixels a frame until it is in place
  (`crazyfighter_player_enter` 0x0796A0, `crazyfighter_player_fly_in` 0x0796C7).
- An enemy or enemy shot touching the jet takes health unless a not-hurt flag is set, with a hit
  flash of 32 (`crazyfighter_enemy_touch` 0x0368A0).
- Movement: Left/Right move the jet by 4 and tilt it, Up/Down move it (`crazyfighter_move_player`
  0x079B5F).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to shoot and B to "protect", and sets the story as a battle
against hostile alien forces.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the jet *(observed)* |
| A (hold) | fire repeatedly, with a cooldown between shots *(code, `crazyfighter_fire` 0x079C38; shots were seen while A was pressed)* |
| B | smart bomb, uses one from the left counter *(observed)*; also gives a short shield *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → play *(observed)*. In code: stage banner → play → boss → stage end (health refilled) →
next stage (4 stages) → all clear; last life lost → GAME OVER → menu *(code)*.

## Graphics

*(observed)* A top-down city: grey asphalt with lane markings, building roofs, palm trees and
parked vehicles, scrolling downwards. Explosions are large white-and-orange bursts.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 87–111 sample starts per 300 frames throughout. Most
started waves: 0x17EC0D, 0x184171, 0x1874C7.

## Unused content

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists two unreached routines in bank 4 (0x053A4D, 0x053AF2; 381 words) that draw sprites and use 0x1636 and 0x1B84/0x1B86 *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `crazyfighter_main` / `crazyfighter_init` | 0x092C30 / 0x07D839 | per-frame handler / set-up on entry (music 0x13) |
| `crazyfighter_states` | 0x08E8BA | state switch on [0x1633] |
| `crazyfighter_new_game` / `crazyfighter_stage_setup` | 0x08E4EF / 0x08E508 | states 0 and 5: 5 lives, 3 bombs; stage objects |
| `crazyfighter_stage_banner` | 0x08E520 | state 10: stage number |
| `crazyfighter_player_enter_state` | 0x08E5B8 | state 15: jet entering, then state 20 |
| `crazyfighter_play` | 0x08E7DA | state 20: player, enemies, boss, items, HUD |
| `crazyfighter_next_stage` | 0x08E890 | state 0x1E: fade out, then state 5 for the next stage (state 0x19 is game over) |
| `crazyfighter_boss` / `crazyfighter_boss_defeated` | 0x0558CD / 0x05361D | one boss per stage (four kinds) |
| `crazyfighter_player_down` / `crazyfighter_player_respawn` | 0x079B25 / 0x07A4BA | life lost, full health; game over on the last |
| `crazyfighter_extra_life` | 0x07A4F1 | +1 life every 2 000 points, max 10 |
| `crazyfighter_draw_health` | 0x08C913 | health bar, 58 → 18 pieces |
| `crazyfighter_stage_end` | 0x08E5C5 | stage end, all clear after stage 4, GAME OVER |
| [0x1633] / [0x1635] | RAM | state (0, 5, 10, 15, 20, 0x19, 0x1E; table 0xBD2A) / stage 0–3 |
| [0x1637] / [0x1648] | RAM | lives (5, max 10) / health (58) |
| [0x1639]:[0x163A] | RAM | score |
| [0x164E] / [0x164F] / [0x1646] | RAM | player x / y / state (0 entering, 1 flying in, 3 playing, 4 down) |
| `crazyfighter_update_player` | 0x079FCB | entry, fly-in, controls, timers, pick-ups, health |
| `crazyfighter_player_controls` | 0x079D11 | move, fire, second-weapon A, bomb |
| `crazyfighter_fire` / `_fire_weapon0` / `_fire_weapon1` | 0x079C38 / 0x0796ED / 0x0797F9 | A held; spread or fast shot by shot level |
| `crazyfighter_bomb` / `crazyfighter_update_bomb` | 0x079CBC / 0x0821E5 | B: bomb and shield; explosion rings |
| `crazyfighter_player_timers` | 0x079D33 | hit flash and protection countdown |
| `crazyfighter_update_items` / `crazyfighter_drop_item` | 0x07A3C7 / 0x07E1E7 | dropped items (up to 5) |
| `crazyfighter_player_pickup` | 0x079DAD | item effects |
| `crazyfighter_update_shots` | 0x08189E | the jet's shots, up to 12 |
| `crazyfighter_stage_script` | 0x07DFDC | wave records, then the boss phase |
| `crazyfighter_set_wave_table` | 0x07E289 | each of the 4 stages has its own wave script (ROM 0x195CBE / 0x196228 / 0x196BA6 / 0x1973C4) |
| `crazyfighter_update_enemy` | 0x038B7F | per kind (table 0xBD1E); removed after 4 000 frames |
| `crazyfighter_boss0`…`3` / `_boss0_setup`…`3` | 0x055821–0x0558A1 / 0x0540D0–0x0541B3 | the four bosses; health 240/320/400/480, score 200/320/440/560 |
| `crazyfighter_boss_bombed` / `crazyfighter_boss_check_defeated` | 0x0347C3 / 0x0535CC | bomb −16; beaten boss clears enemies and shots |
| `crazyfighter_clear_enemy_shots` | 0x08D0A5 | all enemy shots removed (bomb, beaten boss) |
| `crazyfighter_fire_missiles` / `crazyfighter_missile_hit` | 0x079C87 / 0x081A07 | side missiles with A; homing |
| `crazyfighter_update_item` | 0x07A388 | item movement by kind 1–4 |
| [0x1649] / [0x164A] | RAM | weapon 0/1 / shot level 0–4 |
| [0x1653] | RAM | protection timer |
| [0x1656] / [0x1B88] | RAM | bomb stock (3 at start) / bomb running |
| [0x164B] / [0x164C] | RAM | missile type / missile count |

## Open questions

- Which item kind raises the shot level, changes the weapon, gives missiles or scores; and what [0x1638] is: while it is set the jet is never hurt
  (`crazyfighter_player_timers` 0x079D33), which looks like an invincibility switch; nothing that
  sets it was found yet. (Answered: the bomb gives a shield of 0x60 timer steps *(code)*.)
