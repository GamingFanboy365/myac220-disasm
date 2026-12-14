# Golf

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 12 |
| Program ID | 0x02 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 2 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 112 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 12` |
| Start at the settings screen | `myac220emu ROM -c 112` |

Stroke-play golf seen from behind the golfer, with an overhead map for aiming.

Code entry points *(code, bank 0)*: in bank 0's dispatch table at CPU 0x8194, slot 12 lands on
0x0A1666, which calls **0x05CC41** (per-frame routine) and then the frame wait 0x0A6E50 with
argument 1 (runs every frame, 384 catalog reads in 400 frames *(observed)*). Slot 112 lands on
0x0A167A, which calls **0x09F7B9** (settings screen).

## Gameplay

*(observed)*

1. A fly-over of the hole with "Hole 1", "Par 4" and "Yardage 400Y" for the first hole. It lasted
   about 8 s in the runs made and ended shortly after an A press. A does skip it: the fly-over
   ends when A is pressed or the scroll passes the end of the hole, with sfx 0x4B
   (`golf_flyover_check_end` 0x0400FF) *(code)*.
2. The shot view: the golfer from behind, a HUD with "Hole 1 Par 4", "PIN 400y", the character's
   face with a stroke count, a wind arrow with "6 mph", the club and its range at bottom left
   (for example "3W 242y"), an aim marker with the club range above the fairway, and a curved
   power arc with a ball icon at the right.
3. Left/Right switch to an overhead view of the hole where the aim marker moves; A returns to the
   shot view.
4. A shot: after A presses the power arc moved, the golfer swung, the camera followed the ball
   from behind, then cut to an overhead view of the landing spot.

The exact number of A presses per swing (power and accuracy steps) was not worked out. *(Observed,
ninth pass, `MYAC_WATCH=1689`.)* A tap of A at frame 450 followed by A held 550–600 started the
swing (state 0x0E) at frame 601, the frame A was released; holds of 40 frames every 200 frames
with no tap before them never swung in 12 000 frames.

### Holes and states

*(code, bank 0, sixth pass)*

- **Six holes.** `golf_setup_hole` (0x0A4F3C) switches on the hole [0x1690] through the table at
  0xB7C8 with cases 0–5: each sets the hole's map pointers, view limits and pin position
  ([0x1678]/[0x167A]). So the data holds exactly the six holes that the 3/6 setting can reach.
- **Holing out** *(corrected in the ninth pass)*. Coming within 5 units of the pin on both axes
  (`golf_ball_at_hole` 0x07BAC3) does not hole the ball by itself: it only sends the putt into a
  **cup close-up**, state 0x12 (`golf_cup_setup` 0x07BB06). There the ball rolls against the cup
  and either falls in (result [0x165D] 1 or 3) or rolls past and lips out (result 0 or 2)
  (`golf_cup_collide` 0x07BD84). The close-up ends when the ball stops, drops below the rim or
  leaves the screen area (`golf_cup_check_end` 0x07C9A2); a holed ball goes on to the scorecard
  (state 0x13, `golf_draw_scorecard` 0x05EC53), a lipped-out one back to the landing view (see
  "At the cup" below) *(code)*. Earlier passes read state 0x12 as "holed". *(observed)* With
  `golf_ball_at_hole` patched to always return 1 (`MYAC_PATCH="0:0x07BAC3=0x9241,0x9A90"`) and the
  putt view forced (`MYAC_POKE="1689=15@400"`), a putt entered state 0x12 at frame 676, the result
  [0x165D] stayed 0, and the game went back to the landing view (state 0x0C) at frame 918, not to
  the scorecard.
- **Cup close-up details** *(code, ninth pass)*. On entering the close-up the ball's rolling speed
  is scaled by a fraction taken from fixed bands of the pin distance and the putt strength
  (`golf_cup_speed_factor` 0x07C4D2, `golf_cup_place_ball` 0x07C768). *(Tenth pass.)* A ball that
  goes in circles into the cup in steps of 15 degrees and 2 units of radius
  (`golf_cup_set_circle_steps` 0x07D29F, used by `golf_cup_collide`).
- **Putt assist** *(code, ninth pass)*. A putt whose strength [0x1724] is up to about 0x10 past
  the distance band it falls in is cut back to that band's top value (0x0C, 0x18, 0x20, … 0x50)
  (`golf_putt_trim_strength` 0x093A97, called by `golf_start_putt` 0x093B8A).
- **Game states** [0x1689]: 0 hole set-up, 0x0A fly-over, 0x0B overhead aim view, 0x14/0x0D shot
  view, 0x0E swing, 0x0F flight, 0x0C landing view, 0x15/0x10 putt view, 0x11 putt, 0x12 cup close-up,
  0x13 scorecard (switch table 0xB6CC). The swing state ends when the swing animation passes frame
  0x0D; the flight ends when [0x1664] reaches [0x1652] or [0x173E] is 1; on the green the putt view replaces
  the shot view.

*(code, bank 0, seventh pass)*

- **Pars** of holes 1–6: 4, 3, 5, 3, 4, 5 (`golf_hole_par` 0x05EABD, table 0xB754; hole 1's Par 4
  matches the fly-over). A hole is **given up at three times par**: when the strokes reach
  3 × par − 1 they are set to 3 × par and the hole ends (`golf_check_stroke_limit` 0x05EB04).
- **Lies.** After a shot lands, lies 4 and 5 put the ball back where it was hit from, with one
  penalty stroke (`golf_landing_result` 0x0926CB; which terrain they are, for example water or
  out of bounds, is not pinned). The lie announcement is followed by a wait of the sound's length
  in milliseconds divided by `frame_time_ms` (0x0A4B41), which always returns 20 (a 50 Hz frame)
  *(code, tenth pass)*; at 60 frames a second the wait is therefore shorter than the sound
  *(inferred)*. From lie 2 the shot goes a fifth of the distance
  (`golf_roll_shot_distance` 0x05D7E5; lie 2 as a bunker is *inferred* from its hit sound).
  *(Eighth pass, code.)* The lie tests: inside the fairway edges of the hole's row table gives
  lie 0 (`golf_in_fairway` 0x044160); inside a bunker shape lie 2 (`golf_in_bunker` 0x043F0B,
  the shapes being the bunkers drawn on the overhead map); the green lie 3; outside the course
  edges lie 4 (`golf_in_course` 0x04403C). The shot view is built once per shot
  (`golf_view_build` 0x055B40): a sky layer, a ground layer from a 21 × 11 grid of view cells,
  scenery sprites, the green and the pin; beyond distance 0x347 the pin is out of sight.
  `golf_ambient_sfx` (0x05E4FA) keeps a looping sound and random ambient sounds going, and
  `golf_show_scorecard` (0x05F30C) shows the scorecard at the end of a hole.
  *(Ninth pass, code.)* In flight the ball sprite gets smaller with depth: frame = depth / 0x50, up
  to 10; the shadow is drawn only up to depth 0x190 (`golf_flight_ball_frame` 0x09CBB4,
  `golf_flight_shadow_frame` 0x09CC2F). After landing, the shot distance is shown as the distance
  / 4, or 3/4 of that on the green, followed by a unit sprite (`golf_landing_roll_step`
  0x091EDA).
- **At the cup** (`golf_cup_update` 0x07CFA3): a holed ball plays sfx 0x5D for a soft putt (power
  up to 0x2F) or 0x5E; a ball that **lips out** plays sfx 0x6F, rolls on and play goes back to
  the landing view.
- **Wind** is rolled again for every hole: 3–9 mph from 12 directions 30° apart
  (`golf_roll_wind` 0x05F48C). The first hole's "6 mph" fits.
- **Swing power.** While A is held in the shot and putt views, `golf_swing_input` (0x05DAC1)
  counts the states of key index 0x0A over a 0x2D-frame window and sets the power [0x171E] from
  that count. No known button maps to key 0x0A; it may be a swing sensor, but that is
  unconfirmed.

## Controls

| Button | Action |
|--------|--------|
| A | leave the aim view; start / set the swing *(observed)*; skip the fly-over *(code, 0x0400FF)* |
| Left / Right | aim; shows the overhead view while aiming *(observed)* |
| Up / Down | change club (1W → 3W seen with Up) *(observed)* |
| B | no visible effect in the shot view *(observed, one test)* |

## Settings screen

Title "GOLF SETTINGS", one page *(observed)*:

- **CHOOSE CHARACTER**: Name, Power and Skill stars and a portrait. Right cycles Emily (power 3,
  skill 5, the default) → Jack (4, 4) → Sarah (4, 5) → Ryan (5, 4) → Emily.
- **CHOOSE HOLES**: 3 or 6. Left and Right both toggle between the two; no third value appeared.
- A = OK starts the round, B = BACK.

The character chosen does not obviously change the golfer drawn in the shot view in the one run
made (the golfer looked the same blue-cap, fair-haired figure); not checked carefully.

Hand-over *(code)*: at launch the settings code writes 0x0378 to RAM 0x0001 at 0x09FE8C, the same
marker scheme as Tennis (0x03E7 / 0x0378 then values from RAM 0x0000); the game reads RAM 0x0001
at 0x0A4E18 shortly after start.

## Screens and modes

Settings → fly-over → shot view ↔ overhead aim view → ball-flight view → landing view
*(observed)* → on the green the putt view → cup close-up → scorecard, or back to the landing view after a lip-out *(code)*. Later holes and the end
of the round were not reached in the emulator.

## Graphics

*(observed)* The fly-over and the aim view use a large overhead picture of the hole (fairway
stripes, trees, bunkers, green). The shot view is a pseudo-3D scene with sky, tree line and
mountains. HUD text is drawn in a small yellow font.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 12`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 114 distinct sprite images (2-bpp 18, 4-bpp 83,
6-bpp 13; most common sizes 64×64 (24), 32×32 (15), 8×16 (14)), 68 layer images and 8 meta-sprites.
The run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Music plays during the fly-over (several samples
in the 0x1789E8–0x1968AA wave range start together from frame 14 and repeat). Once the shot view
starts the level drops to near silence with short effects (for example waves 0x0E244D at the
start of the shot view, 0x0EB359 repeating while aiming, 0x0F6C83 around the swing).

*(code)* The hit sound depends on the lie and the club: sfx 0x5A from lie [0x1623] = 2, else
0x53–0x55 for clubs 0–2, 0x56–0x58 for clubs 3–9 and 0x59 for the rest, each of the three picked
by the value [0x171E] (up to 0x17, up to 0x2F, above); the putter plays 0x5B/0x5C at frame 0x18 of
the putt (`golf_play_hit_sfx` 0x05E476, `golf_play_sfx_by_power` 0x05E43C). That [0x171E] is the
swing power is *(inferred)*.

## Unused content

Checked: all four characters and both hole counts are selectable. The hole set-up has exactly
six cases, so no hole is left out *(code)*. Not checked: whether the characters differ in play.

**Unreachable power code** *(code, seventh pass)*: `golf_clamp_power` (0x05F57E) caps the swing
power [0x171E] at 0x47 and then jumps straight to its epilogue (`PC = 0xF86C` at 0x05F590). The
730 words after the jump, 0x05F592–0x05F86B, never run; they read the key-0x0A counters
0x172E/0x172F and end by setting the power from `rand` plus 0x18. *(observed)* In a 3 000-frame
run with A held for 40 frames every 200 frames, a break on 0x05F57E stopped at frame 542, but a
break on 0x05F592 never did. Nothing on screen shows it. See
[Games: unused content](../unused-content-games.md).

## Notes for ports

- Runs every frame (wait argument 1).
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378 (see Settings screen and the
  Tennis article for the layout of that block).

### Code map

*(code, bank 0)* The settings screen is one copy of the common settings template (state [0x1600]:
0 enter page, 1 page shown, 0xA back to the menu, 0xB start the game; values from 0x1602).

| Routine or RAM | Address | Role |
|---|---|---|
| `golf_settings` | 0x09F7B9 | settings screen (catalog 112): A/B page forward/back, Up/Down row, Left/Right value |
| `golf_settings_write_handoff` | 0x09FE78 | writes 0x03E7, 0x0378 and the chosen values to RAM 0x0000.. |
| `golf_main` | 0x05CC41 | per-frame game handler (screen 12) |
| `golf_init` | 0x0A4E37 | first-frame set-up |
| `golf_set_state` | 0x05E5BF | state [0x1689], previous [0x168A] |
| `golf_setup_hole` | 0x0A4F3C | state 0: hole 0–5 (table 0xB7C8), pin position |
| `golf_state_flyover` / `golf_flyover_check_end` | 0x040000 / 0x0400FF | state 0x0A; A or the end of the scroll stops it |
| `golf_state_overhead_view` | 0x0401DA | state 0x0B: aim view |
| `golf_load_shot_view` / `golf_load_putt_view` | 0x09C850 / 0x09373B | states 0x14 / 0x15 |
| `golf_swing_anim_done` / `golf_putt_anim_done` / `golf_flight_done` | 0x09CBA1 / 0x093991 / 0x09CC97 | state changes in the shot |
| `golf_ball_stopped` / `golf_ball_at_hole` | 0x093DEA / 0x07BAC3 | ball at rest; within 5 of the pin → cup close-up (state 0x12) |
| `golf_cup_setup` / `golf_cup_place_ball` / `golf_cup_speed_factor` | 0x07BB06 / 0x07C768 / 0x07C4D2 | close-up set-up; ball speed scaled by distance and strength bands |
| `golf_cup_collide` / `golf_cup_check_end` | 0x07BD84 / 0x07C9A2 | ball against the cup (result 1/3 in, 0/2 out) / end of the close-up |
| `golf_start_putt` / `golf_putt_trim_strength` | 0x093B8A / 0x093A97 | putt start; strength trimmed to the band top |
| `golf_flight_ball_frame` / `golf_flight_shadow_frame` | 0x09CBB4 / 0x09CC2F | ball size by depth / shadow up to depth 0x190 |
| `golf_landing_roll_step` | 0x091EDA | landing view; shot distance readout |
| `golf_play_hit_sfx` / `golf_play_sfx_by_power` | 0x05E476 / 0x05E43C | hit sound by lie, club and power |
| `golf_draw_scorecard` | 0x05EC53 | state 0x13 |
| `golf_hole_par` / `golf_check_stroke_limit` | 0x05EABD / 0x05EB04 | pars 4,3,5,3,4,5 / give up at 3 × par |
| `golf_landing_result` | 0x0926CB | lies 4/5: ball back, one penalty stroke; waits the announcement's length / 20 ms |
| `frame_time_ms` | 0x0A4B41 | frame time for sound waits: always 20 (ms) |
| `golf_cup_set_circle_steps` | 0x07D29F | ball circling into the cup: 15° and 2 units a step |
| `golf_in_fairway` / `golf_in_bunker` / `golf_in_course` | 0x044160 / 0x043F0B / 0x04403C | lie tests: 0 fairway, 2 bunker, 4 outside the course |
| `golf_view_build` | 0x055B40 | shot view: sky, ground grid, scenery, green, pin |
| `golf_ambient_sfx` / `golf_show_scorecard` | 0x05E4FA / 0x05F30C | ambient sounds / scorecard |
| `golf_roll_shot_distance` | 0x05D7E5 | distance by club, power, rand; lie 2 a fifth |
| `golf_cup_update` | 0x07CFA3 | holed (sfx 0x5D/0x5E) or lip-out (sfx 0x6F) |
| `golf_roll_wind` | 0x05F48C | wind 3–9 mph, 30° steps, per hole |
| `golf_swing_input` | 0x05DAC1 | counts key 0x0A while A is held → power |
| `golf_clamp_power` | 0x05F57E | power at most 0x47; the rest of the body never runs |
| [0x1690] / [0x168F] | RAM | hole / holes to play |
| [0x1691] / [0x171E] | RAM | strokes / swing power |
| [0x171D] | RAM | club (0x0D putter) |

## Open questions

- How many presses make a swing, and what do power and accuracy depend on?
- Which input key index 0x0A is (it sets the swing power while A is held), and does the
  character's Power / Skill change the shot? (Answered: wind is rolled again for every hole, 3–9
  mph *(code)*.)
- What follows the scorecard after the last hole? Not traced.
- (Answered: six holes are stored, cases 0–5 of `golf_setup_hole`; A skips the fly-over *(code)*.)
