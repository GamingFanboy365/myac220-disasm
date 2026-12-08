# City Battle

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 292 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Main menu carousel, entry 13 of 19. No settings screen is shown |
| Settings screen | none (slot 392 is not a settings slot) |
| Start the game directly | `myac220emu ROM -c 292` |

A horizontally scrolling shoot-'em-up over a city. Program 0x32 is shared with Ice Hockey and
Curling. The menu name string is not in any Mini Game list; the game is reached only from the
carousel ([docs/game-list.md](../../docs/game-list.md)).

Code entry points *(code, bank 3)*:

- Start-up copies the catalog number to RAM 0x2155 at 0x0B5A30; getter 0x0B7135.
- The dispatcher at 0x0B3AD4 (limit 0x18A, table at CPU 0x800B) sends slot 292 to 0x0B3D44,
  which calls **0x030000** and then the frame wait 0x0AFF98 with argument 2 (logic every second
  frame).

## Gameplay

*(observed)*

- "LEVEL 1" blinks over the city, then the player's ship flies in from the left. It is drawn white
  for a short time and then red with a blue exhaust flame (the white phase is *inferred* to be the
  usual entry blink).
- The background scrolls; tall stone towers pass in front of the skyline.
- Enemies: waves of jets (green, then blue, then red formations) that fire small bullets, a red
  motorbike and a red tank on the road at the bottom.
- Destroyed enemies explode; the score went from 00000 to 00020 after shots hit.
- The energy bar at the top left shrank after the ship was hit, and in a 2 700-frame run the lives
  counter went from ×5 to ×4.
- Power-ups and the use of the bottom bar were not seen in action.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the ship in all directions: Right moved it right, Up moved it to the top of the screen *(observed)* |
| A | fire *(observed: enemies exploded and the score rose while A was being pressed)* |
| B | not determined (perhaps selects the highlighted power-up; *inferred* only from the bar's design) |

## Settings screen

None.

## Screens and modes

"LEVEL 1" → play *(observed)*. A boss, level end, game over and continue screens were not reached.

## Graphics

*(observed)*

- Top HUD: an energy bar, a ship icon with **×5**, and **SCORE 00000**.
- Bottom HUD: a bar with five boxes, **MISSILE, LASER, RIPPLE, OPTION, FORCE**, under a yellow and
  black hazard stripe.
- Background: a sky with clouds, a distant skyline and a nearer layer of brown buildings, plus tall
  towers that scroll past in front.

The power-up bar's names resemble the power meter of Konami's *Gradius* series, whose weapons
include Missile, Laser, Option and a Force Field (checked against StrategyWiki's *Gradius III*
weapons page). This is a resemblance of interface wording only; no assets were compared.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 292`, A pressed every 40 frames from
frame 200, with short Left, Right and Up holds) recorded 105 distinct sprite images (2-bpp 8, 4-bpp
97; most common sizes 64×64 (30), 64×32 (22), 64×16 (14)), 1 layer image and no meta-sprites. The
run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Continuous music with effects: about 100 sample starts per
300 frames, most often waves 0x1BFB26, 0x1C47BA, 0x15C5C7, 0x1CBE1A and 0x1AF5A2.

The music loops: with the repro below, 72–111 sample starts in every 300-frame window to frame
2700 (100, 103, 89, 72, 83, 81, 86, 102, 111) *(observed)*. An earlier emulator build stopped the
music at frame 2348, when the song looped (also in Crazy Moto and Racing); that was the emulator,
now fixed ([docs/spu.md](../../docs/spu.md) §7).

Repro: `MYAC_SPU_TRACE=1 myac220emu ROM -c 292 -f 2700 -i C:200:200:204` and count the
`spu start` lines per 300 frames.

## Unused content

None found yet. Not examined beyond the first part of level 1.

## Notes for ports

- Logic every second frame (wait argument 2).
- No settings hand-over: the game uses its own defaults.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `citybattle_main` / `citybattle_init` | 0x030000 / 0x030094 | per-frame handler / set-up on entry |
| `citybattle_load_level` | 0x03010B | state 0: palettes, 0x200 × 0xD0 map |
| `citybattle_level_intro` | 0x030629 | state 1: LEVEL banner |
| `citybattle_state_play` | 0x0306B2 | state 2: per-frame play |
| `citybattle_state_level_clear` | 0x030834 | state 3: next level; after level 4 → state 4 |
| `citybattle_state_game_complete` | 0x030F83 | state 4: final banner → menu |
| `citybattle_state_pre_game_over` / `citybattle_state_game_over` | 0x030FF1 / 0x031030 | states 6 and 5: game over → menu |
| [0x1607] / [0x1608] | RAM | state 0–6 / level (4 levels) |

## Open questions

- How the power-up bar works (what fills it, which button selects).
- Boss behaviour and continue rules. (There are **4 levels**, then a final banner and the menu;
  game over also returns to the menu, with no continue state in the code *(code,
  `citybattle_state_level_clear` 0x030834)*.)
