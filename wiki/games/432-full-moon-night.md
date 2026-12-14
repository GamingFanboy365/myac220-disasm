# Full Moon Night

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 432 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → ACTION, entry 31 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 432` |

A single-screen platform puzzle at night: a grey werewolf starts at the bottom of a misty valley
below a dark castle; a golden key and a wooden door are on the top ledge, and a green zombie
guards a blue potion on a ledge at the right *(observed)*.

Program 0x52 is shared with 12 other games: Fish Killer, [Fly Through Flowers](431-fly-through-flowers.md), Funny Face, Happy Smile, Icecream, [Monkey Brothers](436-monkey-brothers.md), Pass Maze Road, Pinball, Polar Bear, Return Capsule, Telescope Pole, Color Stone Loops. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 432 at 0x08FC7C calls **`fullmoonnight_main` (0x07539D)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 532 at 0x08FC8A runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: only **Level 1** at the top left.
- The screen is framed by earth and grass. Three grassy ledges rise like steps from the bottom
  left to the right, with a separate top-left ledge holding the door and the key. The key turns
  and glints. The zombie shuffles back and forth beside the potion.
- The werewolf jumped and moved about the lower ledges in the scripted runs; the key was not
  reached and the zombie was not met, so the effect of the potion and of touching the zombie were
  not seen.
- The aim is probably to take the key to the door *(inferred from the layout)*.

### Rules

*(code, bank 5)*

- **14 levels** ([0x160A] 0–13). `fullmoonnight_main` runs the level while [0x1609] is 0;
  [0x160C] = 1 starts the level [0x160B] (the next one, or the same one after a loss) and 2 exits.
- Each level is set up once (music 9, TEXT layer and map, the level's objects from tables:
  werewolf, key, door, potion, zombie and platforms) (`fullmoonnight_level_setup` 0x07016A,
  `fullmoonnight_load_level` 0x0701A6; the object names are *inferred* from the screen).
- Left/Right change the x speed [0x1617] by 400; A pressed on the ground jumps (sfx 0x30, y speed
  −2400); B pressed sets [0x168D] (`fullmoonnight_read_input` 0x077AAE).
- **B drinks a potion** *(sixth pass)*: with B pressed while standing on the ground, a potion of
  type 0x0A or 0x0B that overlaps the player is used up and the player's form [0x161E] becomes 2 or
  0, with [0x160F] = 40 (`fullmoonnight_drink_potion` 0x07A970). So the potions change the hero's
  form; what each form can do was not followed.
- **Objects** *(sixth pass)*: a level's objects come in eight kinds, with a row of eight counts
  per level in the table at 0xD69C: 0 zombies (walk back and forth on their ledge), 1 a beast with
  a health bar that walks, turns and shoots (only on level 13), 2 spikes, 3 springboards that throw
  the player up, 4 potions, 5 coloured capsules and 6 coloured pads (touching a capsule puts the
  player on the pad of the same colour), 7 platforms. The kinds were matched by starting levels 1,
  6, 10, 12 and 13 with `MYAC_POKE` (160B = level, 160C = 1); level 6 has four capsules and four
  pads *(observed)*.
- **Key and door** *(sixth pass)*: touching the key takes it (sfx 0x31); touching the door while
  holding it opens the way through (sfx 0x0B, [0x1624] = 1) (`fullmoonnight_check_key_and_door`
  0x07AA91).
- **Losses** come from touching spikes, a zombie, the beast or its shot
  (`fullmoonnight_check_spikes` 0x07AB1B, `fullmoonnight_check_enemy_contact` 0x07AC8B).
- **Level clear:** once the werewolf is through the door ([0x1624]), the door animates and the
  clear message (sprite 0x57 frame 1, frame 0 on the last level) is shown; then the next level, or
  the exit after level 14 (`fullmoonnight_level_clear` 0x077EA6).
- **Loss:** when the werewolf is lost ([0x168A] 1 or 2) it blinks for 30 or 45 game frames and the
  same level starts again (`fullmoonnight_draw_werewolf` 0x08B0E4). There is no lives counter.

No description of this title was found in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for the other Mini
Game articles.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | jump *(observed: A at frame 200, airborne at frames 210–240)* |
| B | drink the potion the hero stands at, changing form *(code, 0x07A970)*; no visible effect away from a potion *(observed)* |
| Up | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Through the door → next level; after level 14 the exit; a loss restarts the level *(code)*.

## Graphics

*(observed)* A painted night scene: a pale moonlit sky, fog, a black castle with spires on a
crag, mossy earth ledges; detailed sprites for the werewolf and the zombie.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sparse: 17–34 sample starts per 300 frames for the whole
run. Most started waves: 0x1B6CC6, 0x1AF118, 0x1A873A.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).
- **Movement physics** *(code, ninth pass)*: positions move by speed / 200 per game frame (divides
  by 0xC8 at 0x079F1D and 0x079F3B in `fullmoonnight_update_player` 0x079EBD); gravity adds 200 to
  the y speed each frame; the x speed is limited to 800, or 600 in one case (index 1 while
  [0x168C] is set) (`fullmoonnight_clamp_x_speed` 0x07A183); with no key held, friction takes 200
  a frame off the x speed (`fullmoonnight_friction` 0x08B71C). With Left/Right adding 400 a press
  and the jump starting at −2400 (see Rules), a jump rises for 12 frames *(inferred from these
  numbers)*.
- The player's form decides the size of its collision box: forms 0 and 1 share one size (index 1
  into the tables 0xD746/0xD747), the others the other (`fullmoonnight_form_box_index` 0x07A168).

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `fullmoonnight_main` | 0x07539D | per-frame handler |
| `fullmoonnight_init` | 0x07540A | on entry: system_init, RAM clear, sub_0754B1, 12 palette sets |
| `fullmoonnight_clear_unused_sprites` | 0x07566C | frees sprite slots used last frame but not this one |
| `fullmoonnight_do_pending_fade` | 0x0754DB | fade request [0x168E]: 0x5A in, 0x5B out |
| [0x1600] / [0x1601] | RAM | sprite slots used last frame / this frame |
| [0x168E] | RAM | fade request |
| `fullmoonnight_start_level` | 0x0754B1 | sets the level to play |
| `fullmoonnight_level_setup` | 0x07016A | once per level: music, map, objects |
| `fullmoonnight_draw_level_map` | 0x070000 | TEXT layer and map of the level (13 cases) |
| `fullmoonnight_load_level` | 0x0701A6 | object records from tables |
| `fullmoonnight_update` | 0x077B2B | per-frame logic |
| `fullmoonnight_read_input` | 0x077AAE | walk, jump, B flag |
| `fullmoonnight_level_clear` | 0x077EA6 | door, message, next level or exit |
| `fullmoonnight_draw_werewolf` | 0x08B0E4 | the werewolf; blinking and restart after a loss |
| [0x160A] / [0x160B] | RAM | level 0–13 / level to start |
| [0x160C] | RAM | 1 start a level, 2 exit |
| [0x1617] / [0x1618] | RAM | werewolf x / y speed |
| [0x168A] | RAM | 1/2 = lost |
| `fullmoonnight_update_player` | 0x079EBD | form, movement, potion, teleport, key and door, spikes, enemies |
| `fullmoonnight_drink_potion` | 0x07A970 | B on a potion: new form |
| `fullmoonnight_move_player` | 0x07A1D0 | speeds against platforms and springboards |
| `fullmoonnight_friction` / `fullmoonnight_clamp_x_speed` | 0x08B71C / 0x07A183 | x friction 200; limit 800 (600) |
| `fullmoonnight_form_box_index` | 0x07A168 | collision box size by form |
| `fullmoonnight_check_key_and_door` / `fullmoonnight_check_teleport` | 0x07AA91 / 0x07ABBF | key (sfx 0x31), door (sfx 0x0B); capsule → pad |
| `fullmoonnight_check_spikes` / `fullmoonnight_check_enemy_contact` | 0x07AB1B / 0x07AC8B | losses |
| `fullmoonnight_update_zombies` / `_update_beast` / `_beast_act` / `_beast_fire` | 0x078085 / 0x078B22 / 0x0762C7 / 0x0767A0 | enemies |
| `fullmoonnight_update_springboards` | 0x0786D7 | springboards |
| `fullmoonnight_draw_beast_health` | 0x08B77B | level 13: the beast's health bar |
| 0x1648 + kind | RAM | pointers to the eight object lists |
| [0x161D]/[0x161E] | RAM | hero animation / form |

## Open questions

- What each form (0 and 2 from the potions) can do, and how the beast of level 13 is beaten.
- (Answered: B drinks a potion and changes the hero's form; touching a zombie is a loss *(code)*.)
- `fullmoonnight_draw_level_map` has 13 cases for 14 levels; which level shares a map was not
  checked.
