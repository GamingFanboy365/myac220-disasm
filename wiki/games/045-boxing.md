# Boxing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 45 |
| Program ID | 0x01 (the menu program itself) |
| Flash bank | 0 |
| Menu path | Main menu carousel, entry 8 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 145 (program 0x01) |
| Start the game directly | `myac220emu ROM -c 45` |
| Start at the settings screen | `myac220emu ROM -c 145` |

First-person boxing against one computer opponent, in rounds with a 99-count clock.

Boxing runs inside the menu program, so starting it does not go through the bank-switch launcher
([docs/game-list.md](../../docs/game-list.md) marks it †). Its settings twin, slot 145, also
holds program 0x01, so it is one of the 206 twins that "equal their partner" in
[docs/menu.md](../../docs/menu.md), yet it **is** a settings screen. The settings slots are
therefore 15, not 14: the 14 that differ from their twins, plus 145 *(observed and code)*.

Code entry points *(code, bank 0)*: dispatch slot 45 → 0x0A18DD, which calls **0x07BA40**
(per-frame routine) and then the frame wait 0x0A6E50 with argument 1 (every frame; 384 catalog
reads in 400 frames *(observed)*). Slot 145 → 0x0A18EE → **0x00F86A** (settings screen).

## Gameplay

*(observed)*

- "ROUND 1", then "FIGHT!". The opponent stands in the middle of a lit ring, seen from the
  player's position; blue sleeves and gloves enter the view at the edges once the fight starts
  (probably the player's arms *(inferred)*).
- HUD: "1P" with a health bar and three round markers at top left, the clock (starting at 99) in
  the middle, the opponent's health bar, markers and portrait at top right.
- The clock counted down about one unit per 69 emulated frames *(observed: 99 → 67 between
  frames 400 and 2600)*.
- The view turns around the ring as the fighters move.
- In the scripted runs the player's health bar fell (it turned orange) while the opponent's stayed
  full, so none of the tested inputs landed a punch that registered.

## Controls

Not determined. A, B, the D-pad and A+B / Up+A / Down+B combinations were pressed in two runs
without a clear, repeatable response *(observed)*. The opponent's guard and punches animate on
their own.

## Settings screen

Title "BOXING SETTINGS", one page *(observed)*:

- **CHOOSE OPPONENTS**: Attack / Defense / Move / Speed stars and a portrait. Right cycles four
  boxers: red (4/3/4/4, the default), gold-headgear (3/3/5/3), purple-and-orange (attack 4, defense 4, move 4; speed
  not read), blue (3/4/5/5).
- **CHOOSE DIFFICULTY**: EASY → MEDIUM → HARD.
- A starts the fight.

The chosen boxer is the opponent drawn in the ring (gold after the gold one was chosen)
*(observed)*. The same four star sets appear, in the same order, on the Fencing settings screen
(see [020-fencing.md](020-fencing.md)) *(observed)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x00FF9E; the game
reads RAM 0x0001 at 0x07A05F (same marker scheme as Tennis).

## Screens and modes

Settings → ROUND 1 / FIGHT! → bout *(observed)*. Knock-downs, later rounds and the end of a bout
were not reached.

## Graphics

*(observed)* A ring with ropes and corner posts in front of a dark crowd under spotlights, a
large opponent sprite (several frames for guard, punches and being hit), the player's sleeves and
gloves at the screen edges, and the HUD described above.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 45`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 799 distinct sprite images (2-bpp 195, 4-bpp 137,
6-bpp 467; most common sizes 64×64 (141), 64×16 (68), 64×8 (68)), 3 layer images and 10
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Two longer samples at the start (waves 0x14EB75 at
frame 17 and 0x152C4D at frame 167, about one second each, around "ROUND 1" and "FIGHT!"). No
background music: the level is silent between effects. Punch or hit effects (0x15EFF3, 0x15776F,
0x1563C3) play during the bout.

## Unused content

None found yet. Checked: all four opponents and three difficulties are selectable. Not unused,
but worth noting: slot 145 is a real settings screen although its table entry equals slot 45.

## Notes for ports

- Logic every frame (wait argument 1).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.
- Because Boxing lives in program 0x01, starting it from the menu does not switch banks.

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602); the game
side has few named routines yet.

| Routine or RAM | Address | Role |
|---|---|---|
| `boxing_settings` | 0x00F86A | settings screen (catalog 145): A/B page forward/back, Up/Down row, Left/Right value |
| `boxing_settings_write_handoff` | 0x00FF8A | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `boxing_main` | 0x07BA40 | per-frame game handler (screen 45) |
| `boxing_init` | 0x07A0D8 | first-frame set-up |

## Open questions

- Which buttons punch, block and dodge?
- How are rounds won, and how many rounds are there (three markers per side suggest three
  *(inferred)*)?
