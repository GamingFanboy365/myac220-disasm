# Swim

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 24 |
| Program ID | 0x42 |
| Flash bank | 4 |
| Menu path | Main menu carousel, entry 17 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 124 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 24` |
| Start at the settings screen | `myac220emu ROM -c 124` |

A freestyle swimming race: the player against three computer swimmers. Swim is the only carousel
game in program 0x42; Run, Fencing and Racing are 0x43 in the same bank, and both programs use the
same dispatcher *(code)*.

Code entry points *(code, bank 4)*:

- Start-up copies the catalog number to RAM 0x214F at 0x090E64; getter 0x09211F.
- The dispatcher at 0x08E1E2 (limit 0x14C, table at CPU 0x8194) sends slot 24 to 0x08E224, which
  calls **0x084EA6** and then the frame wait 0x03FFB8 with argument 1 (logic every frame).
- Settings: slot 124 → 0x0A17B5 → **0x00F30D** in bank 0.

## Gameplay

*(observed)*

- Four swimmers on the blocks, labelled (top to bottom) **COM3**, **COM2**, **COM1** and **1P**.
- **READY!**, then **GO!** (about frame 400 with `-c 24`), the dive, and the race.
- HUD: at the top left a curved gauge next to a small swimmer's head; its arc changes colour
  (green, yellow) during the race. At the top centre, a digital clock **0.000**. The curved gauge
  is the **speed** gauge; a second, small upright **breath** gauge appears beside the swimmer
  while they are in mid-pool (see *Rules* below).
- The camera follows the player's swimmer (red cap). At about frame 1 400 the swimmers reached the
  wall and turned (clock about 36–39 s).
- With `-c 24` the player's swimmer dives and swims with **no input at all**, and the race looked
  the same with no input, with A pressed every 8 frames, with A and B alternating, and with Left
  and Right alternating: in all four runs the clock and the swimmers' places matched at frame
  1 500 (clock 40.0 s).
- The finish and any results screen were not reached (2 400 frames).
- *(Eleventh pass; code, each observed by patching the routine out.)* The crowd animates by
  redrawing its text window every 0x14 frames (`swim_animate_crowd` 0x06CFA6; patched out, the
  crowd rows stop changing); the "2008" sponsor boards are sprites placed every 0x80 px
  (`swim_draw_ad_boards` 0x06D25F); the five yellow lane ropes are sprites too
  (`swim_draw_lane_ropes` 0x06D31E).

**Clock speed**: the clock showed about 40 s at frame 1 500, 1 100 frames (18.3 s at 60 frames per
second) after GO, i.e. it runs about 2.1 times faster than real time. In the settings-start run it
went from 0.064 (frame 600) to 40.672 (frame 1899), about 1.9 times real time. Run's clock, in the
same bank, runs at real time *(observed)*. This is the game's own rate, not emulator timing: the
clock adds 32, 34 or 37 thousandths every frame (1.9–2.2 × real time at 60 frames a second), the
step chosen by the event; a direct start, with no settings marker, uses the fastest step
(`swim_update_clock` 0x085421, `swim_clock_rate` 0x084EEE) *(code, bank 4)*.

### Rules *(code, bank 4, sixth pass)*

- **Race length.** [0x1608] is the number of pool lengths: 2, 4 or 8 for 100, 200 or 400 m
  (`swim_clock_rate` 0x084EEE); a swimmer finishes when their length count reaches it
  (`swim_update_swimmer` 0x06EC4A). A direct `-c 24` start, with no settings marker, races
  **400 m (8 lengths)**.
- **Speed.** A presses set the player's speed [0x1611] (16–31, see *Controls*); while swimming the
  velocity is speed × 4 (`swim_player_velocity` 0x0857A5).
- **Breath.** While the player is in mid-pool ([0x1607] = 1, x 0x11B–0x525) the breath gauge drains
  at speed / 4 a frame (`swim_update_breath` 0x08553B). **B** in mid-pool takes a breath: the
  swimmer lifts their head (pose 5), the gauge refills and sfx 0x72 plays (`swim_player_input`
  0x085261). When the gauge has been empty for 30 frames the swimmer goes **out of breath**
  (pose 6, the upright pose seen in the runs) and the speed drops to 8
  (`swim_pose_out_of_breath` 0x06E935).
- **Poses.** Each swimmer record holds a pose state 0–10: on the block, ready, set, dive, swim,
  breath, out of breath (the player only), turn, finish, win, lose (switch table 0xC96C).
- **Computer swimmers.** Each has a pace class 0–2 (all different on the first length); after each
  turn the class moves by one at random, and the speed for the length comes from a table plus
  (length − 1) × 3 plus the class, less rand mod 3 (`swim_cpu_pick_pace` 0x06F791).
- **Places.** On finishing, a swimmer's record takes the race clock and a place counted from the
  swimmers already finished (`swim_record_finish` 0x06F66F); place 0 gets the win animation,
  the others the lose animation.

*(observed)* With `-c 24`, A every 8 frames from frame 560 and B pressed at frames 700, 900 and
1 100 (`MYAC_WATCH=1746`): pose 4 (swim) at 579, **5 (breath) at 707** after the first B, back to 4
at 755, **6 (out of breath) at 875**, 4 at 1 086, 5 at 1 100 after the third B, 4 at 1 148 and 7
(turn) at 1 347. The B at 900 came while the swimmer was out of breath and changed nothing.

## Controls

| Button | Action |
|--------|--------|
| A (repeated presses) | swim faster *(observed after a start from the settings screen, one comparison; see below)* |
| B | take a breath while in mid-pool *(code; observed: pose 5 after B)* |
| Left / Right | not read *(observed: no effect after a direct start)* |

Two races were started from slot 124 with the default event (A at frame 200, GO at about frame
596). With A pressed every 8 frames from frame 560, the player's swimmer reached the turn wall at
frame 1899 (clock 40.672). With no input after the settings screen, at the same clock the swimmer
was still in mid-pool, switching between swimming and an upright, resting pose *(observed)*.

After a **direct** `-c 24` start, no tested input (none, A, A/B alternating, Left/Right
alternating) changed anything: the clock and the swimmers' places matched at frame 1 500. The
player's swimmer seems to be computer-controlled when the settings hand-over is missing
*(inferred)*.

*(code)* The swimmer is not computer-controlled: A presses only set the speed, which stays at 16
or more (8 while out of breath), so they swim without input. A presses less than 16 frames apart
(8 frames apart in a second stroke mode) raise the speed up to 31, and 40 frames without a press
drop it back to 16; B in mid-pool takes a breath (`swim_player_input` 0x085261). (An earlier
reading, "B, once, in the last phase uses the gauge", was wrong *(sixth pass)*.) The upright pose
seen without input is the out-of-breath pose 6, which comes from not pressing B, not from missing
A presses *(code, observed above)*. Presses every 8 frames are not fast enough in the
8-frame mode, which may be why the direct-start runs showed no change *(inferred; which mode a
direct start uses was not traced)*.

## Settings screen

Title "SWIM SETTINGS" *(observed)*: **SELECT EVENT** with **100m FREESTYLE**, **200m FREESTYLE** and
**400m FREESTYLE**, chosen with Up/Down. Footer: SELECT, A OK, B BACK.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x00F7C9 (bank 0);
the game reads RAM 0x0001 at 0x084F03 (bank 4).

## Screens and modes

Settings → blocks with lane labels → READY! → GO! → race → turn *(observed)*. After the finish the
result board lists place, lane name and time for each swimmer (`swim_draw_result_board` 0x06DCE9);
A races again, B leaves to the settings screen (catalog + 100, `swim_exit` 0x085810) *(code)*.
The race banners play sfx 0x6B, 0x6E and 0x75 (`swim_draw_phase_banner` 0x06DA62) *(code)*.

## Graphics

*(observed)* An indoor pool in perspective with blue water, yellow lane ropes with white floats,
starting blocks, tiled sides and a grandstand with spectators and sponsor-style boards behind. A
"2008" board is visible on the far wall. The camera cuts between a view from the blocks and a
side-on follow view.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 24`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 966 distinct sprite images (2-bpp 327, 4-bpp 98,
6-bpp 541; most common sizes 64×32 (153), 64×16 (108), 64×8 (103)), 196 layer images and 39
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Few sample starts (3–15 per 300 frames: waves
0x131E84, 0x12B62C, 0x1276CE, 0x135BDC), but the recorded level stays steady from about 6 s on,
so long looping samples (crowd or water) are likely *(inferred)*. *(code, sixth pass)* The crowd
is sfx 0x6C on channel 0, joined by sfx 0x6D on channel 1 from race phase 2
(`swim_ambient_sfx` 0x08576C); the player's strokes play sfx 0x70 (`swim_stroke_sfx` 0x06F73D),
the dive sfx 0x6F and a breath sfx 0x72.

## Unused content

None found yet. Checked: the three events are selectable.

## Notes for ports

- Logic every frame (wait argument 1).
- The race clock advances about 1.9–2.2 displayed seconds per real second by design *(code)*; a port
  should keep the per-frame step.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `swim_main` / `swim_init` | 0x084EA6 / 0x084F3E | per-frame handler / set-up on entry |
| `swim_clock_rate` | 0x084EEE | lengths [0x1608] 2/4/8 by event if the 999/888 marker is set, else 8; also picks the clock step |
| `swim_setup` | 0x084F8A | state 0: screen, swimmers, race variables |
| `swim_race` / `swim_update_phase` | 0x0851FB / 0x085487 | state 1: phases intro → ready → start → swim → finish |
| `swim_player_input` | 0x085261 | press rate sets the speed 16–31; B in mid-pool takes a breath (sfx 0x72) |
| `swim_update_swimmer` | 0x06EC4A | per-swimmer pose switch (table 0xC96C, 11 cases), turns, finish |
| `swim_init_swimmer` | 0x06E456 | resets one swimmer record |
| `swim_pose_block` … `swim_pose_lose` | 0x06E505–0x06EBD2 | poses 0–10 (block, ready, set, dive, swim, breath, out of breath, turn, finish, win, lose) |
| `swim_pose_out_of_breath` | 0x06E935 | pose 6: gauge empty 30 frames; speed 8 |
| `swim_update_breath` / `swim_set_breath` | 0x08553B / 0x085627 | drain the breath gauge in mid-pool / set it |
| `swim_set_speed` / `swim_player_velocity` | 0x0855BE / 0x0857A5 | speed gauge / velocity = speed × 4 |
| `swim_cpu_pick_pace` | 0x06F791 | computer pace class and speed per length |
| `swim_record_finish` | 0x06F66F | finish time and place |
| `swim_start_dive_splash` / `swim_start_turn_splash` | 0x06F521 / 0x06F59E | splash animations |
| `swim_stroke_sfx` / `swim_ambient_sfx` | 0x06F73D / 0x08576C | stroke sfx 0x70 / crowd 0x6C and 0x6D |
| `swim_write_handoff` / `swim_exit` | 0x0857C2 / 0x085810 | event hand-over to RAM 0x0000–0x0002 / exit to the settings screen |
| `swim_draw` / `swim_draw_swimmer` | 0x06CF3C / 0x06D722 | draws everything / one swimmer |
| `swim_camera_for_x` / `swim_scroll_pool` | 0x06D1B2 / 0x06CFE3 | camera follows the swimmer |
| `swim_draw_speed_gauge` | 0x06D9EB | the curved top-left gauge *(observed: hidden by a RETF patch)* |
| `swim_draw_breath_gauge` | 0x06DA25 | breath gauge beside the swimmer, mid-pool only *(observed: hidden by a RETF patch)* |
| `swim_draw_phase_banner` | 0x06DA62 | READY!/GO!/finish banners *(inferred)* |
| `swim_draw_result_board` / `swim_draw_result_row` | 0x06DCE9 / 0x06DEC8 | result board |
| `swim_update_clock` / `swim_draw_clock` | 0x085421 / 0x06D875 | 32/34/37 thousandths a frame; max 9:59.999 |
| `swim_result` / `swim_result_input` | 0x085697 / 0x085709 | state 2: result board; A again, B leave |
| [0x1601] / [0x1609] | RAM | state 0–2 / race phase 0–4 |
| [0x1602]:[0x1603]:[0x1604] | RAM | clock min : s : thousandths |
| [0x1608] | RAM | number of lengths 2/4/8; also the clock step selector |
| [0x1607] | RAM | 1 while the player is in mid-pool (x 0x11B–0x525) |
| [0x1611] | RAM | player's speed 16–31 (8 out of breath) |
| `swim_animate_crowd` / `swim_draw_ad_boards` / `swim_draw_lane_ropes` | 0x06CFA6 / 0x06D25F / 0x06D31E | crowd every 0x14 frames / "2008" boards every 0x80 px / five lane ropes |
| [0x160B] / [0x160C] / [0x160D] | RAM | out-of-breath request / breath request / frames with the gauge empty |
| 0x1746 / 0x1769 / 0x178C / 0x17AF | RAM | swimmer records of 0x23 words (player first): +0 pose, +9 x, +0x1B length, +0x1C place |

## Open questions

- Which stroke mode a direct start uses, and so why A every 8 frames changed nothing there. (The
  press rate sets the speed and the fast clock is the game's own rate *(code)*. A direct start
  races 400 m *(code)*.)
- (Answered: the "two-colour arc" at the top left is the speed gauge, and the upright pose is
  out of breath *(code, observed)*.)
