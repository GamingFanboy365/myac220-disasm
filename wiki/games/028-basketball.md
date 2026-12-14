# Basketball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 28 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 7 of 19. No settings screen is shown |
| Settings slot | 128 exists and points at program 0x01, but it has no screen (see below) |
| Start the game directly | `myac220emu ROM -c 28` |

A first-person basketball shoot-out against the clock with a moving hoop.

Code entry points *(code, bank 0)*: dispatch slot 28 → 0x0A1801, which calls **0x09F732**
(per-frame routine) and then the frame wait 0x0A6E50 with argument **2** (logic every second
frame *(inferred from the argument; the same argument gives half-rate catalog reads in Baseball
and Table Tennis)*).

## Gameplay

*(observed)*

- "LEVEL 1", then "START!". A basketball sits at the bottom of the screen and the hoop slides left
  and right along the back wall.
- A throws the ball; the view follows it up to the hoop and back. A basket adds **100** to SCORE.
- The target is shown as **GOAL 800**. A countdown clock starts at **00:35**.
- At zero: "TIME UP!", then "GAME OVER!" (with 100 points scored), then the main menu returns with
  Basketball highlighted.
- Reaching the goal and the next level were not achieved by the scripted inputs.

### Rules *(code, bank 0, eighth pass)*

- **10 levels**, each with its own goal from the word table 0xE7B8 (`basketball_goal_reached`
  0x085B15); level 1's is the 800 seen. In one-player play, reaching the goal ends the level at
  once with **COMPLETED!** (`basketball_update_score` 0x085BAF); time up below the goal gives
  **GAME OVER!**. After level 10 comes **CONGRATULATION!** (`basketball_msg_completed_anim`
  0x08B192). Game over, a win, a draw and the congratulation all leave to the catalog.
- **Points** per basket are 100, 200, 400 or 800, rising with a basket count [0x1692]
  (`basketball_points_for_streak` 0x085C6D; up to 2, up to 4, up to 6, more).
- **Hoop.** It slides between x 0x4100 and 0xBF00 (`basketball_move_hoop` 0x0857A2) and speeds up
  as the score nears the goal; each change of speed plays sfx 0xB2 and swaps the palette
  (`basketball_set_hoop_speed` 0x085F01).
- **Shot.** The ball is thrown when A is released after being held more than 5 frames
  (`basketball_read_shot_input` 0x0854CE). The strength is always 9: `basketball_shot_strength`
  (0x0854C4) returns a constant, so how long A is held does not matter.
- **Aim** *(tenth pass)*. Every throw is aimed at the hoop's depth and height: strength 9 always
  gives full power, and the throw has no sideways speed (`basketball_release_ball` 0x09F25D). The
  ball starts from the hands' x: `basketball_launch_ball` (0x09F0F4) copies the hands' x
  0x1630 to the ball's x 0x16B5. Left / Right move the hands by 0x200 a tick within
  −0x4100..0x4100 (`basketball_move_hands` 0x09F4B7) *(code)*. *(observed)* With Left held from
  frame 350 to 450 the hands' x went 0 → 0xBF00 (−0x4100) and the ball at the bottom of the
  screen moved to the left edge; a throw at frame 500 then started with ball x 0xBF00, against 0
  without Left. So whether a throw scores depends on lining up the hands with the sliding hoop
  *(inferred)*.
- **Ball at the rim** *(code, tenth pass)*: a ball touching the rim bounces off with a random
  sideways speed, sfx 0xB5 (`basketball_rim_bounce` 0x085A38); a miss plays sfx 0x6F or 0x3C
  (`basketball_play_miss_sfx` 0x08611E); a basket plays sfx 0xB4 and a cheer
  (`basketball_score_basket` 0x085F8E).
- **Praise** in the clock panel (`basketball_pick_praise` 0x085F46, `basketball_draw_praise`
  0x08AADF): "Not bad!" after the first basket of a streak, "Perfect!" or another message at
  random after more baskets in a row, and another message after more than two misses in a row
  *(code; "Not bad!" and "Perfect!" observed by the naming pass)*.
- **Basket effects** (`basketball_start_basket_effect` 0x085B2E): sparkles for the first basket
  of a streak, coloured rings for 2–6 in a row, a blended effect beyond *(code; sparkles and
  rings observed)*. Points of +100, +100, +200, +200, +400 were seen for five baskets in a row
  *(observed)*, as the streak table gives.
- **Two players** ([0x166D] set): each plays one timed turn (2P PLAY banner); then equal scores
  give **DRAW!**, otherwise **1P WIN!** or **2P WIN!** (`basketball_msg_time_up_anim` 0x08B031,
  `basketball_msg_winner_begin` 0x08B0DA). The two-player clock is **0:40**
  (`basketball_reset_play` 0x09F643), and every fifth throw the hoop speed becomes 50, 100, …
  300 in turn, keeping its direction (`basketball_reset_ball` 0x086526) *(code, tenth pass)*.
- **Banners** (`basketball_message_update` 0x08B2C0, message state [0x166B]): LEVEL n, START!,
  1P / 2P PLAY, TIME UP!, GAME OVER!, 1P / 2P WIN!, COMPLETED!, DRAW!, CONGRATULATION! (seen by
  the eighth naming pass with the message state poked).

Clock speed: the 35 on-screen seconds took about 4 300 emulated frames (START! at about frame
300, TIME UP! at about frame 4 600), i.e. one displayed second per about 120 frames
*(observed)*. The code explains it: `basketball_game_clock` (0x08AB86, bank 0, fourth pass) takes
one second off the clock every **60 calls** ([0x1691]), but the game logic runs only 30 times a
second (wait argument 2), so one displayed second lasts two real seconds, 120 frames, as observed
*(code; that the clock routine is called once per game tick is inferred from the match with the
observed rate)*. The clock is mm:ss ([0x168E] minutes, [0x168F] seconds); in the last minute a beep
(sfx 0xB8) sounds with fewer than 6 seconds left, and at 0:00 `basketball_time_up` (0x08AB76) ends
the period.

## Controls

| Button | Action |
|--------|--------|
| A | shoot *(observed; shots followed both short presses and 30-frame holds)* |
| Left / Right | move the hands and the ball sideways; the throw starts from there *(code, observed; see Aim)* |
| Up | no clear effect in the tests made *(observed)* |

## Settings screen

None is shown. The table still has a settings twin, slot 128, which points at the menu program
like the other 14 settings slots ([docs/menu.md](../../docs/menu.md)). Its case at 0x0A1812
*(code, bank 0)*:

- If the previous screen number (RAM 0x2151) plus 100 equals 128, i.e. the player is coming back
  from Basketball, it writes 0 as the next screen (the main menu).
- Otherwise it calls 0x09E543 (which only calls 0x084A20) and switches straight to slot 28.

`myac220emu ROM -c 128` therefore starts Basketball at once *(observed)*. This is the same flow
as a settings screen (carousel → 1xx → game → 1xx → menu) with the screen left out. A finished
Basketball settings screen is still in the ROM, unused; see Unused content.

## Screens and modes

LEVEL 1 / START! → shooting → TIME UP! → GAME OVER! → main menu *(observed)*. Later levels not
reached.

## Graphics

*(observed)* A brick-walled indoor court with graffiti and a wooden floor, a blue backboard on a
pole, a large ball sprite at the bottom and a smaller one in flight, a hand sprite after a throw,
and a HUD with SCORE, an LED-style clock and GOAL. The HUD layout (SCORE / clock / GOAL) matches
Ice Hockey's in bank 3 *(observed)*.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 28`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 74 distinct sprite images (2-bpp 4, 4-bpp 51,
6-bpp 19; most common sizes 16×32 (14), 64×64 (9), 16×16 (8)), 1 layer image and no meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

*(code, bank 0, ninth pass)* Before the sprites are drawn, `basketball_set_ball_layer` (0x0857C7)
clears sprites 0–0x14 and sets the sprite slot bases by the ball's depth (0x16B9/0x16BA), in
three bands. The slot order decides what is drawn on top, so this is how the ball passes behind
or in front of the hoop *(inferred)*.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Loud background music throughout (many repeating
samples from frame 32, for example waves 0x18795A, 0x1914B4, 0x19114E), with shot and basket
effects on top (0x13FD3B, 0x1407B5 after shots; 0x0DA0F5 and 0x0D6993 near the end).

## Unused content

- **A Basketball settings screen, left out** *(code, bank 0; shown in the emulator)*:
  `basketball_settings_main` (0x0A1946) is a complete settings page, "BASKETBALL SETTINGS"
  with "PLAYER SELECT" and 1 Player / 2 Players figures, in the style of the other sports'
  settings screens. No case of the menu's switch and no pointer leads to it, and its own
  first frame exits at once to "this number − 100", i.e. to the game; only with that exit
  patched out does the page appear *(observed)*. So a settings screen did exist and was
  switched off, and slot 128 is what remains of its place in the flow *(inferred)*. Command:
  [Games: unused content](../unused-content-games.md). Its input code is the generic settings
  kind, with pages (A next, B back) and rows (`basketball_settings_input` 0x0A1C35), but page 0
  holds only the player choice and any page past it starts the game
  (`basketball_settings_set_page` 0x0A1D51): with the page shown, A at frame 350 set the state
  [0x1600] to 0x0B (start) at once *(observed)*.
- **Slot 128** *(code)*: described above. It calls 0x09E543 once before the game; what
  0x084A20 does was not examined.
- **A power meter that draws nothing** *(code, tenth pass)*: `basketball_power_meter_update`
  (0x08A949) still runs, steps a meter value toward the strength × 5 after each release, clears
  sprites 0x64–0x6F and works out a position beside the hands, but draws no sprite. *(observed)*
  A break on 0x08A949 stops at frame 272, so it is called; with its first word patched to RETF
  (`MYAC_PATCH="0:08A949=9A90"`, throws at frames 500 and 600) all 351 frames written from 0 to
  700 were identical to an unpatched run. Probably left over from a hold-for-power shot, like
  the constant strength *(inferred)*. See
  [Games: unused content](../unused-content-games.md#basketball-a-power-meter-that-draws-nothing-bank-0).

## Notes for ports

- Logic at 30 Hz (wait argument 2).
- No settings screen: Basketball starts the same way from slot 28 and slot 128. Earlier notes
  said there is no settings hand-over at all; the code shows the game does check for one: on its
  first frame, if RAM 0x0000/0x0001 hold the markers 0x03E7/0x0378 it copies word 0x0002 to
  [0x166D] (else 0), and `basketball_main` then sets [0x166B] to 4 or 0 from it *(code, bank 0,
  `basketball_read_handoff` 0x09F016)*. Since no screen writes such a block for Basketball, a block
  left in RAM by another game's settings screen could be picked up *(inferred; not tested)*. What
  [0x166B] controls was not traced.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `basketball_main` | 0x09F732 | per-frame handler (screen 28) |
| `basketball_init` | 0x09F5DF | ppu_init, resource_init |
| `basketball_read_handoff` | 0x09F016 | optional hand-off block → [0x166D] |
| [0x166D] | RAM | hand-off word 2, or 0 |
| [0x166B] | RAM | 4 or 0, set from [0x166D] |
| `basketball_game_clock` / `basketball_draw_clock` | 0x08AB86 / 0x08AA5B | clock: 1 s per 60 calls; beep in the last 6 s |
| `basketball_time_up` | 0x08AB76 | end of the period |
| `basketball_message_update` | 0x08B2C0 | banner state machine (table 0xE7E0) |
| `basketball_read_shot_input` / `basketball_shot_strength` | 0x0854CE / 0x0854C4 | A held > 5 frames, release throws / always 9 |
| `basketball_goal_reached` / `basketball_update_score` | 0x085B15 / 0x085BAF | goal by level (table 0xE7B8) / COMPLETED! |
| `basketball_points_for_streak` | 0x085C6D | 100 / 200 / 400 / 800 |
| `basketball_move_hoop` / `basketball_set_hoop_speed` | 0x0857A2 / 0x085F01 | hoop slide / faster near the goal, sfx 0xB2 |
| `basketball_set_ball_layer` | 0x0857C7 | sprite slot order by ball depth (ball behind or in front of the hoop, inferred) |
| `basketball_launch_ball` / `basketball_release_ball` | 0x09F0F4 / 0x09F25D | throw start (ball x = hands x) / speeds to the hoop's depth and height |
| `basketball_move_hands` | 0x09F4B7 | Left/Right move the hands' x 0x1630 (±0x200, within ±0x4100) |
| `basketball_rim_bounce` / `basketball_score_basket` / `basketball_play_miss_sfx` | 0x085A38 / 0x085F8E / 0x08611E | rim bounce / basket / miss sound |
| `basketball_pick_praise` / `basketball_draw_praise` | 0x085F46 / 0x08AADF | praise message in the clock panel |
| `basketball_start_basket_effect` | 0x085B2E | sparkles, rings or blended effect at the hoop |
| `basketball_reset_play` / `basketball_reset_ball` | 0x09F643 / 0x086526 | per level or player (2P clock 0:40) / per throw (2P hoop speed) |
| `basketball_power_meter_update` | 0x08A949 | power meter that draws nothing (unused remains) |
| `basketball_msg_time_up_anim` / `basketball_msg_winner_begin` / `basketball_msg_completed_anim` | 0x08B031 / 0x08B0DA / 0x08B192 | after time up; 2-player winner; next level or CONGRATULATION! |
| [0x1666] / [0x16AA] / [0x1699] / [0x169B] | RAM | game state / level 0–9 / score / goal |
| [0x168E] / [0x168F] | RAM | clock minutes / seconds |

## Open questions

- **Clock speed** (answered from code): one displayed second is 60 game ticks, and the game runs
  30 ticks a second, so the 35-second clock lasts about 70 s on hardware too, unless the hardware
  runs the loop faster than the emulator; not checked on hardware. Ice Hockey shows the same
  effect, not checked in its code.
- (Answered: Left / Right move the hands, and the throw starts from their x *(code, observed)*;
  shot strength is fixed at 9; reaching the goal ends the level with COMPLETED! and the next
  level follows *(code)*.)
