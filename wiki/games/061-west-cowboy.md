# West Cowboy

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 61 |
| Program ID | 0x12 |
| Flash bank | 1 |
| Menu path | Mini Game → ACTION, entry 4 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 61` |

A Wild West gunfight seen from above at an angle: the player's cowboy (black hat, red trousers,
bottom left) faces an outlaw (green hat, top right) on a plank floor *(observed)*.

Program 0x12 is shared with 14 other games: [Robot War](056-robot-war.md), 30 Degree, [Cups Changing](058-cups-changing.md), Paopao, Big Shot Checker, Happy Night, Bumper Balls, Sea Fight, [Highway Racing](068-highway-racing.md), [Track Racing](069-track-racing.md), Pocket Change, [Polar Slot Machine](081-polar-slot-machine.md), Brain Challenge, [Mini Soccer](083-mini-soccer.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 61 at 0x0C3B48 calls **`westcowboy_main` (0x020000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 161 at 0x0C3B56 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1", then a "WANTED" poster for the outlaw with a **DANGER LEVEL** of star icons and
  **REWARDS 1000**.
- A count from **5** down to **1**, a small gold icon, then the fight starts. The money counter
  at the bottom right starts at **$00000**.
- A makes the cowboy draw and fire; the bullet flies towards the outlaw. The outlaw steps aside
  and fires back; in one run both shots missed and the fight went on.
- With A pressed every 8 frames from the start, both men fired several times and both fell at
  about frame 1060; "GAME OVER" followed at frame 1480 and the game left to the menu (frame 1490,
  `-c 61`).
- In the generic run (A pressed during the count) the player lost: "YOU LOSE" appeared twice,
  then "GAME OVER" at about frame 1000 and the game left to the menu at frame 1020.
- A won fight was not seen, so the reward and the next level were not seen. In code the fight is
  won when the last outlaw falls (sfx 0x4A, state 5; `westcowboy_outlaw_hit` 0x022F10) *(code,
  ninth pass)*.

### Rules

*(code, bank 1)*

- **The count:** the digit shown is 5 − [0x1600] / 30, with sfx 0x10 every 30 game frames
  (`westcowboy_draw_countdown` 0x020717), so one number a second.
- **Input is ignored until frame 0x95 of the fight** (149 game frames, after the count):
  `westcowboy_player_input` (0x020762) returns at once before that. So **firing during the count
  does nothing**; it is not punished, it is simply not read.
- **Dodging:** holding Left or Right starts a dodge to that side (player action 1 or 2); releasing
  it returns (actions 9 and 10). A shoots (actions 3–8). Keys are read only while the cowboy
  stands or dodges (`westcowboy_player_input`, `westcowboy_player_update` 0x0218F6).
- The player's bullet speed depends on the level [0x1602]; firing plays sfx 0x47
  (`westcowboy_player_fire` 0x020B94).
- **Money:** the counter is "$", two digits of [0x1603] and three fixed zeros, so the money
  counts in thousands (`westcowboy_draw_money` 0x0209E5); REWARDS 1000 on the poster is one step
  of it *(inferred)*.
- **Outlaws** *(ninth pass)*: levels 1–4 have one outlaw each, of kinds 0x36, 0x3F, 0x08 and 0x2B;
  levels 5–8 have two or three (`westcowboy_outlaws_init` 0x020D42). When the player's bullet is
  one or two lanes short of an idle outlaw's lane, that outlaw dodges with a chance by kind: 30,
  60, 90 and 100 % for the four level-1–4 outlaws (`westcowboy_outlaws_dodge` 0x0242FE).
- **Outlaw shots** *(ninth pass)*: an outlaw aims at the lane the player stands in when it fires
  (sfx 0x48; `westcowboy_outlaw_fire` 0x020BD6), and a bullet only hits if the player is still in
  that lane when it arrives (`westcowboy_check_player_hit` 0x02417F), so dodging out of the lane
  avoids it.
- *(Tenth pass, code.)* On levels 5–8, outlaw 3 does not shoot while a living partner (outlaw 1
  or 2) stands in the next lane; another shooter is picked instead (`westcowboy_outlaw3_blocked`
  0x023C6E). The player cannot fire while an outlaw shows the first frames of its fall, frames 5–7
  (`westcowboy_outlaw_falling` 0x0243DD).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move and A to shoot, and describes the aim of each level as
defeating all the enemies.

## Controls

| Button | Action |
|--------|--------|
| A | draw and fire *(observed)* |
| Left / Right (hold) | dodge to that side; release to step back *(code, `westcowboy_player_input` 0x020762; in the emulator the cowboy dropped low during a Left hold)* |
| B, Up, Down | not read by the duel input *(code, 0x020762)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → WANTED poster → count 5…1 → fight → YOU LOSE / GAME OVER → menu *(observed)*.

## Graphics

*(observed)* A dark plank floor between rope-wrapped posts and an ornate gold border, seen at a
slant; large shaded sprites for the two gunmen with shadows; a parchment poster with a portrait.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 93–137 sample starts per 300 frames while the game runs.
Most started waves: 0x1C6F3F, 0x1C7F4F, 0x1C503F.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08). The danger level on the poster has more star slots than were lit
(level 1); higher levels probably light more *(inferred)*.

## Notes for ports

- Logic every second frame (wait argument 2).
- After GAME OVER the game exits on its own to the catalog in RAM 0x215B.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `westcowboy_main` / `westcowboy_init` | 0x020000 / 0x02005C | per-frame handler (table 0xB4C4) / set-up on entry |
| `westcowboy_setup_level` | 0x0200CE | state 0: scene, variables |
| `westcowboy_level_banner` | 0x02095C | state 1: LEVEL n |
| `westcowboy_wanted_poster` | 0x0203DD | state 8: poster; A continues |
| `westcowboy_fight` | 0x0202DF | state 2: the duel |
| `westcowboy_win_banner` | 0x020A72 | state 5: won fight, next level |
| `westcowboy_lose_banner` / `westcowboy_game_over_exit` | 0x020B07 / 0x0208E7 | states 6 and 7: YOU LOSE, GAME OVER → menu |
| `westcowboy_final_banner_exit` | 0x020872 | state 4: final banner → menu (not seen) |
| [0x1601] / [0x1600] | RAM | screen state / frames in the state |
| [0x1602] | RAM | level |
| `westcowboy_draw_countdown` | 0x020717 | the 5…1 count, sfx 0x10 |
| `westcowboy_player_input` | 0x020762 | after frame 0x95: dodge and fire |
| `westcowboy_player_update` | 0x0218F6 | player actions 0–10 |
| `westcowboy_player_fire` | 0x020B94 | the player's bullet, speed by level |
| `westcowboy_outlaws_init` / `westcowboy_outlaws_dodge` | 0x020D42 / 0x0242FE | outlaws per level / dodge chance by kind |
| `westcowboy_outlaw_fire` / `westcowboy_check_player_hit` | 0x020BD6 / 0x02417F | aimed at the player's lane / hit if still in it |
| `westcowboy_outlaw_hit` / `westcowboy_last_outlaw` | 0x022F10 / 0x0243BA | outlaw falls; last one wins the fight |
| `westcowboy_draw_money` | 0x0209E5 | $ and the money in thousands |
| [0x161C] / [0x161B] | RAM | player action / its frame |
| [0x1603] | RAM | money (thousands) |

## Open questions

- How many hits end a fight. (Answered: firing during the count is ignored, not punished *(code)*.)
- Does the reward go into the money counter? (Answered: 8 levels, one outlaw on levels 1–4 and two
  or three on 5–8 *(code)*.)
