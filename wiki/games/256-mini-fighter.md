# Mini Fighter

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 256 |
| Program ID | 0x33 |
| Flash bank | 3 |
| Menu path | Main menu carousel, entry 19 of 19. No settings screen is shown |
| Settings screen | none (the game has its own character select) |
| Start the game directly | `myac220emu ROM -c 256` |

A one-on-one fighting game with small, big-headed fighters. Mini Fighter is program 0x33; the
other bank 3 carousel games are 0x32, but slot 256 is handled by the same dispatcher *(code)*.

Code entry points *(code, bank 3)*:

- Start-up copies the catalog number to RAM 0x2155 at 0x0B5A30; getter 0x0B7135.
- The dispatcher at 0x0B3AD4 (limit 0x18A, table at CPU 0x800B) sends slot 256 to 0x0B3B10, which
  calls **0x0560D7** and then the frame wait 0x0AFF98 with argument 2 (logic every second frame).

## Gameplay

*(observed)*

- **Select characters**: five fighters in two rows; a green bracket marks the cursor and a name tag
  at the top left shows the name. Pressing Right steps through them in this order, then wraps:

  | Position | Look | Name tag |
  |----------|------|----------|
  | top left | white hair, brown jacket | Eric |
  | top right | blond hair, red jacket | Tony |
  | bottom left | green hair in bunches, purple dress | Judy |
  | bottom middle | spiky yellow hair, blue outfit | Selina |
  | bottom right | black hair, white shirt | Cherry |

  The names are read from small sprite text and should be checked against the ROM strings.

- With A pressed at the select screen (cursor on Eric), the player fought as Eric against Judy.
- Stage: a street-side bar with the sign **JACK BAR**, a bartender, a spectator with green spiky
  hair, and a red carpet with a yin-yang symbol on the floor. The view scrolls sideways with the
  fighters.
- HUD: both fighters' portraits at the top corners, two health bars, and a round timer in a
  diamond between them, starting at **90** and counting one per second (60 frames), i.e. real time.
- "ROUND 1" and "FIGHT!" start the round. Combo counters such as **2 hits** and **3 hits** appear.
- Special moves: a blue energy projectile from Eric, an umbrella attack and a spinning attack from
  Judy, and large hit sparks.
- The round was still running at frame 2 700 (timer 52); no round end was seen.

### Rules

*(code, bank 3, fourth pass)*

- **A match is best of three rounds.** When a round ends, the fighter with more health gets the
  round win ([0x161B] player, [0x161C] opponent); the second round win shows the match banner,
  otherwise the next round starts (`minifighter_update_banner` 0x05589B). The round-over test
  compares the two fighters' health, so a round that runs out of time goes to the fighter with
  more health left.
- **After a match:** a lost match leaves the game. A won match counts in [0x1617] and the next
  opponent follows on the next stage ([0x161E] + 1, at most 5); after more than four match wins the
  game leaves (`minifighter_update_banner`). So a full run is five matches *(inferred from "past 4
  wins")*; whether an ending picture is shown before leaving was not checked.
- **Banner voices:** each banner plays a voice sound (table 0xE76B): 0x31, 0x39, 0x33, 0x30, 0x32,
  and for the round banner 0x35–0x38 by the round number (`minifighter_banner_voice` 0x056056;
  that they are "ROUND n" calls is *inferred*).
- **Input:** during a fight the player's A, B, Left, Right, Up and Down are read into the fighter's
  key record (`minifighter_read_player_keys` 0x050361). *(sixth pass)* Their presses, holds and
  releases go into a key history with the frame number (`minifighter_update_key_history`
  0x050479); `minifighter_read_command` 0x0504DD turns the press times into a command number and
  `minifighter_player_moves` 0x052B14 picks the move from it, so moves come from key sequences.
  Which sequence makes which move was not decoded. The computer picks its moves with rand(100)
  (`minifighter_cpu_control` 0x0522A5).
- **Health and power** *(sixth pass)*: each fighter starts with health **124** (0x7C); a hit takes
  4 (`minifighter_apply_hit` 0x053CFB, written at 0x053F86; 0x7C → 0x78 observed). Each hit also adds
  4 to the power value of both fighters, capped at 100 (`minifighter_add_power` 0x053C18; +4
  observed; that the second HUD bar shows it is *inferred*).
- **Round timer** *(sixth pass)*: 90 seconds, set at fight set-up (`minifighter_set_round_timer`
  0x054C41).
- **Combo counter** *(sixth pass)*: while a fighter's hit count is above 1 and its timer runs, the
  "n hits" sprite shows the count (`minifighter_draw_combo_count` 0x055B8F).
- **Projectiles** *(sixth pass)*: some moves launch a projectile that flies until it leaves the
  stage; two projectiles that meet cancel each other (sfx 0x2D), and one that reaches the other
  fighter counts as a hit (`minifighter_projectile_contacts` 0x0541D9,
  `minifighter_move_projectile` 0x0516E1). The computer picks plans at random from three tables
  (`minifighter_cpu_plan` 0x051FF5).
- **Hit flash:** a hit can flash the stage palette for 0x18 frames (`minifighter_start_flash`
  0x054BF2; the large hit sparks seen in play *(inferred)*).

*(code, bank 3, eleventh pass)*

- **Move numbers** (fighter record +0x12, from `minifighter_command_to_move` 0x052858): 0 stand,
  5 crouch, 6 / 0x0C walk, 0x12 jump (0x1A / 0x1B by facing), 0x18 / 0x0F the A / B attack
  standing, 3 / 0x19 crouching, 9 / 0x0A in the air, 0x1F–0x22 the four special moves, 0x24 the
  power move, 0x16 guard, 0x13 knocked into the air, 0x14 / 0x15 landed / getting up.
- **Specials blocked:** while the counter at record +0x06 runs, a special move becomes a plain A or
  B attack (0x18 / 0x0F) (`minifighter_is_special_move` 0x051AFD, used by
  `minifighter_player_moves` 0x052B14).
- **Power move** 0x24 uses one stock (record +0x02) and can start only from stand, crouch, walk or
  a ground attack (moves 0, 3, 5, 6, 0x0C, 0x0F, 0x18, 0x19; `minifighter_can_start_power_move`
  0x052819).
- **Guarding.** A guarded hit does a quarter of the damage, at least 1. The guard counts only while
  the defender faces the attacker and is in a move that can guard (0, 1, 2, 5, 6, 8, 0x0B, 0x0C,
  0x16: standing, walking, crouching, guarding and the like); in any other move the guard flag
  (+0x07) is cleared (`minifighter_apply_hit` 0x053CFB, `minifighter_move_can_guard` 0x053AF7).
- **Turning:** a fighter turns to face the other only while standing, crouching or walking
  (`minifighter_move_can_turn` 0x0535AD).
- **Move-0x25 projectiles** (effect states 0x0B–0x0E) are not used up when they hit a fighter, and
  when two projectiles meet the other kinds burst while these fly on
  (`minifighter_is_power_effect` 0x0541B2).
- **Computer opponent** (`minifighter_cpu_control` 0x0522A5): it guards against an attack move
  (`minifighter_is_attack_move` 0x052254) within 0x40 px with a 50% chance, and always against a
  special. Against a projectile it throws its own when more than 0x95 px away (not character 3),
  jumps when more than 0x63 px away, and guards otherwise. With power above 49 it uses the power
  move with a 31% / 61% / 100% chance for 1 / 2 / 3 stocks, checked every 0x78 frames.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the cursor on the select screen *(observed)*; move the fighter *(inferred)* |
| A | choose a fighter *(observed)*; attack: a blue projectile left Eric just after A at frame 450 *(observed timing; which input makes a projectile rather than a punch is not known)* |
| B | on the select screen: leave to the menu *(code, `minifighter_select_update` 0x0509F9)*; in the fight not determined |
| Up, Down, A+B | not determined |

## Settings screen

None. The character select is part of the game.

## Screens and modes

Select characters → stage → ROUND 1 / FIGHT! → round *(observed)*. Round end, later rounds, a
next opponent or an ending were not reached in play; in code a match is best of three rounds and a
won match leads to the next opponent and stage, up to five (see Rules). The opponent is chosen at random from the four
other fighters (`minifighter_pick_opponent` 0x05092B) *(code, bank 3)*. The round timer counts
30 calls per displayed second; at the 2-frame wait that is 60 frames, real time, as observed
(`minifighter_round_timer` 0x054C6A) *(code)*.

## Graphics

*(observed)* A detailed painted background (bar front with Chinese-style signs, lanterns, yellow
walls and wooden floor), large fighter sprites with many animation frames, and effect sprites.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 256`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 481 distinct sprite images (4-bpp 461,
6-bpp 20; most common sizes 64×64 (130), 64×8 (66), 8×64 (44)), 63 layer images and 1 meta-sprite.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Continuous music with effects: about 100–145 sample starts per
300 frames for the whole 2 700-frame run, most often waves 0x3D4F5D, 0x3D5C53, 0x3D16DD, 0x3D7483 and
0x3D7D25 (all in the 0x36xxxx–0x3Dxxxx range). The music did not stop. (City Battle, Crazy Moto and
Racing stopped only in an earlier emulator build that lost the music on song loops, now fixed; see
[docs/spu.md](../../docs/spu.md) §7.)

## Unused content

None found yet. Checked: all five fighters can be reached on the select screen.

## Notes for ports

- Logic every second frame (wait argument 2).
- Program 0x33 shares the bank 3 dispatcher with program 0x32.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `minifighter_main` / `minifighter_init` | 0x0560D7 / 0x055E41 | per-frame handler (table 0x05E772) / set-up on entry |
| `minifighter_transition` | 0x055D5E | screen transitions by [0x1601]; 3 = leave |
| `minifighter_select_setup` / `minifighter_select_update` | 0x050859 / 0x0509F9 | states 1–2: Select characters |
| `minifighter_pick_opponent` | 0x05092B | random opponent among the other four |
| `minifighter_fight_setup` | 0x054E21 | state 4: stage, fighters, timer 90 |
| `minifighter_round_timer` / `minifighter_draw_timer` | 0x054C6A / 0x0552DD | 30 calls per second |
| `minifighter_round_end` | 0x054678 | result poses, round wins, banners |
| `minifighter_show_banner` / `minifighter_update_banner` | 0x054EC0 / 0x05589B | banners; round to more health, best of three, next opponent |
| `minifighter_banner_voice` | 0x056056 | banner voices; 0x35–0x38 by round |
| `minifighter_read_player_keys` / `minifighter_cpu_control` | 0x050361 / 0x0522A5 | player keys; computer moves |
| `minifighter_draw_hud` | 0x05537E | health bars, names, round-win marks |
| `minifighter_update_camera` | 0x054A48 | view centred between the fighters |
| `minifighter_draw_fight` | 0x055C50 | stage, fighters, effects, HUD |
| `minifighter_update_key_history` / `minifighter_read_command` | 0x050479 / 0x0504DD | key history with frame times / command number |
| `minifighter_player_moves` / `minifighter_set_move` | 0x052B14 / 0x051144 | player's move from the command / start a move |
| `minifighter_update_fighter` | 0x051B24 | animation and move path per fighter |
| `minifighter_hit_test` / `minifighter_apply_hit` | 0x052C72 / 0x053CFB | attack boxes / health −4, power, spark |
| `minifighter_add_power` | 0x053C18 | power +n, at most 100 |
| `minifighter_projectile_contacts` | 0x0541D9 | projectile against projectile or fighter |
| `minifighter_cpu_plan` / `minifighter_cpu_set_move` | 0x051FF5 / 0x052117 | computer plans |
| `minifighter_init_fighter` | 0x054B5E | health 124, start positions |
| `minifighter_set_round_timer` | 0x054C41 | 90 seconds |
| `minifighter_draw_combo_count` | 0x055B8F | "n hits" |
| `minifighter_command_to_move` | 0x052858 | command number → move number |
| `minifighter_is_special_move` / `minifighter_can_start_power_move` | 0x051AFD / 0x052819 | specials 0x1F–0x22 / where the power move may start |
| `minifighter_move_can_guard` / `minifighter_move_can_turn` | 0x053AF7 / 0x0535AD | guard and turn rules |
| `minifighter_is_attack_move` / `minifighter_is_power_effect` | 0x052254 / 0x0541B2 | moves the CPU guards against / move-0x25 projectiles |
| [0x1600] | RAM | state 0–5 (5 = fight) |
| 0x1656 / 0x16DF | RAM | player / opponent fighter records (0x89 words: +0 health, +1 power, +2 power stocks, +3 character, +0x06 special lock-out counter, +0x07 guard flag, +0x12 move) |
| [0x1618] / [0x161A] | RAM | the two fighters' characters |
| [0x161B] / [0x161C] / [0x161E] | RAM | player's round wins / opponent's round wins / stage (at most 5) |
| [0x161D] / [0x1617] | RAM | round number / matches won |
| [0x163B] / [0x163C] | RAM | round timer seconds / frame count |

## Open questions

- Which key sequence gives which command (moves come from key sequences read by
  `minifighter_read_command` 0x0504DD; the move numbers themselves are listed under Rules
  *(code)*).
- Is there an ending picture after the last match? (Answered from code: best of three rounds,
  the next opponent after each won match, at most five stages; see Rules.)
- Exact spelling of the names (read from small sprite text).
