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
next opponent or an ending were not reached. The opponent is chosen at random from the four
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
| `minifighter_update_camera` | 0x054A48 | view centred between the fighters |
| `minifighter_draw_fight` | 0x055C50 | stage, fighters, effects, HUD |
| [0x1600] | RAM | state 0–5 (5 = fight) |
| 0x1656 / 0x16DF | RAM | player / opponent fighter records |
| [0x1618] / [0x161A] | RAM | the two fighters' characters |
| [0x161B] / [0x161C] / [0x161E] | RAM | round wins / round wins / stage |
| [0x163B] / [0x163C] | RAM | round timer seconds / frame count |

## Open questions

- Full move list and button mapping.
- Number of rounds and opponents; is there a story or ending? (The opponent is random *(code)*;
  the round-win and stage counters exist, but the rules that use them were not traced.)
- Exact spelling of the names (read from small sprite text).
