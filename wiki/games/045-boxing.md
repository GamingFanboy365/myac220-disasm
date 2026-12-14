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

### Rules

*(code, bank 0, fourth pass)*

- **Round clock:** starts at 99 and loses one every 60 calls of the game loop
  (`boxing_round_clock` 0x07A61B), so one unit is a second at 60 calls a second; the observed 69
  frames per unit is close to that (the game probably skips calls on busy frames *(inferred)*). At
  0 the round ends with a message and sfx 0xC6. The clock does not run while a fighter is down.
- **Round result** (`boxing_round_result` 0x07AA27): the opponent's health at 0 wins the round for
  the player, the player's at 0 loses it; when the clock runs out the fighter with **more health**
  wins the round (sfx 0x3A).
- **Health:** both fighters start each round with 0xF0 (240) health and the clock at 99
  (`boxing_reset_round` 0x07AD9F). Round wins are drawn as marks at both sides
  (`boxing_draw_round_marks` 0x097500, counters [0x1628]/[0x1629]).
- **Best of three** *(eighth pass)*: at a round's end [0x1628] gets the round when [0x1624] ≤
  [0x1623], else [0x1629] (`boxing_msg_round_over_begin` 0x0977CD). [0x1628] is the player's
  counter: a knock-out of the computer with clock left also adds one to it
  (`boxing_player_hit_cpu` 0x07AFF0) *(code, ninth pass)*. When either side has two round wins the bout ends and the game goes to
  catalog + 100, the settings screen (`boxing_next_round_or_exit` 0x09784A).
- **Banners** *(eighth pass, `boxing_message_update` 0x0979EF)*: ROUND n (sfx 0xC3, 0xC4, 0xC5 for
  rounds 1–3), FIGHT!, YOU WIN! (sfx 0xCD), YOU LOSE! (sfx 0xCE), DRAW!, and K.O., which leads to
  YOU WIN!.
- **Input:** the player's moves come from B, A, Left and Right read together
  (`boxing_player_input` 0x07B986); a punch is one of two animations picked at random with sfx
  0xC7 and 0x22 (`boxing_player_punch` 0x07B90E). Which combination gives which move was not
  pinned.

### Hits and the computer boxer

*(code, bank 0, ninth pass)*

- **Punch damage:** a punch that lands takes its damage value ([0x160C], from the move's
  animation record) off the computer's health, with sfx 0xC8 for the big punches (moves 0x0A,
  0x0C, 0x26, 0x28) and 0xC9 for the others. It is **blocked** (sfx 0xCA) when the computer is in
  one of its two blocking animations. About 29 % of the hits that do not knock the computer out
  put it down (animation 0x14) (`boxing_player_hit_cpu` 0x07AFF0; 0x14 as a knock-down is
  inferred from what follows it).
- **Defence:** at a "defend" step of the player's move, the computer defends with a chance of
  about (45 + 6 × difficulty) %, using one of four defence animations at 25 % each; two of the
  four block (`boxing_player_anim_step` 0x07B252, `boxing_cpu_defence_anim` 0x07B198).
  Difficulty 0–2 is EASY/MEDIUM/HARD, hand-off word 3 in [0x1622].
- **Attack choice**, each time the computer decides (`boxing_cpu_next_action` 0x07B4B8,
  `boxing_cpu_start_attack` 0x07B3A3, `boxing_cpu_after_punch` 0x07B47C):
  - 50 %: a step (always while resting);
  - (25 + 5 × difficulty) %: an attack, a combo of 1 to difficulty + 3 punches, each opened by
    one of six wind-ups;
  - otherwise it stands still;
  - after a combo it rests for 60–179 + (2 − difficulty) × 10 frames.
- **Special state:** after 0x12B frames in which the computer has taken more than 5 hits, its
  next action is animation 0x2F for 0xB4 frames (`boxing_cpu_special_timer` 0x07B8CB). What that
  animation shows was not checked.
- **End-of-round message** (`boxing_end_round_message` 0x07B576): K.O. when the computer's health
  is 0, else YOU WIN!, YOU LOSE! or DRAW!.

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
| `boxing_read_handoff` / `boxing_write_handoff` | 0x07A04A / 0x07A084 | settings words 2–3 → [0x1641], [0x1622] |
| `boxing_round_clock` / `boxing_round_result` | 0x07A61B / 0x07AA27 | clock 99 down; KO or more health wins |
| `boxing_message_update` | 0x0979EF | banner state machine [0x1615] (table 0x958C) |
| `boxing_msg_round_over_begin` / `boxing_next_round_or_exit` | 0x0977CD / 0x09784A | round to [0x1628] or [0x1629] / two wins end the bout |
| `boxing_cpu_update` | 0x07B687 | computer boxer: attacks and hits |
| `boxing_reset_round` | 0x07AD9F | health 0xF0 each, clock 99 |
| `boxing_player_input` / `boxing_player_punch` | 0x07B986 / 0x07B90E | B, A, Left, Right; punches |
| `boxing_player_anim_step` / `boxing_player_hit_cpu` | 0x07B252 / 0x07AFF0 | player move script; damage, blocks, knock-downs |
| `boxing_cpu_defence_anim` | 0x07B198 | four defence animations, two block |
| `boxing_cpu_next_action` / `boxing_cpu_start_attack` / `boxing_cpu_after_punch` | 0x07B4B8 / 0x07B3A3 / 0x07B47C | step, attack or stand; combos; rest |
| `boxing_cpu_special_timer` | 0x07B8CB | special state after more than 5 hits |
| `boxing_end_round_message` | 0x07B576 | K.O., YOU WIN!, YOU LOSE! or DRAW! |
| [0x1623] / [0x1624] / [0x162B] | RAM | player health / opponent health / round clock |
| [0x1628] / [0x1629] / [0x1622] | RAM | player's round wins / computer's round wins / difficulty 0–2 |

## Open questions

- Which buttons punch, block and dodge?
- (Answered: a bout is best of three; a round is won by a knock-out or, at time-up, by more
  health *(code)*.)
