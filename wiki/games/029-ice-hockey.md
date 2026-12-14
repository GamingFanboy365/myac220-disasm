# Ice Hockey

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 29 |
| Program ID | 0x32 |
| Flash bank | 3 |
| Menu path | Main menu carousel, entry 11 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 129 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 29` |
| Start at the settings screen | `myac220emu ROM -c 129` |

A shooting challenge on a rink: one skater at the bottom, a goal with a goalkeeper and defenders
at the top, a points target and a countdown. Program 0x32 also holds Curling, City Battle and
several Mini Game entries ([docs/game-list.md](../../docs/game-list.md)).

Code entry points *(code, bank 3)*:

- Start-up copies the hand-off catalog word 0x0412 to RAM **0x2155** at 0x0B5A30 (bank 3 uses
  0x2155, not 0x214F as banks 0, 2 and 4 do).
- The main loop calls the getter 0x0B7135 at 0x0B3AD4, checks the value against 0x18A and jumps
  through the table at CPU 0x800B (bank 3). Slot 29 lands on 0x0B3AF1, which calls **0x065060**
  (per-frame routine) and then the frame wait 0x0AFF98 with argument 1. The getter is read 284
  times in 300 frames, i.e. every frame *(observed)*.
- Settings: slot 129 → 0x0A182E → **0x097A3E** in bank 0.

## Gameplay

*(observed)*

- "LEVEL 01", then "START!". HUD: **SCORE** (0), a clock starting at **00:40**, and **GOAL 400**.
- Pucks slide in from the sides of the rink towards the skater at the bottom. The goalkeeper and
  two or three defenders move in front of the goal.
- The skater moves left and right along the bottom edge.
- No goal was scored in the scripted runs, so the points per goal and the end of the level were
  not seen.
- The clock ran slower than one displayed second per 60 emulated frames: 40 → 22 took about
  2 300 frames in one run (about 128 frames per second). See Open questions.

The SCORE / clock / GOAL layout is the same as Basketball's (bank 0) *(observed)*.

### Rules *(code, bank 3, sixth pass)*

All game RAM is reached through the pointer [0x2184], which `icehockey_init` sets to 0x1600; the
offsets below are from it.

- **Level targets.** One player: the points target (+0x010) and the seconds (+0x005) come from the
  level's word pair in the table 0xC9CF; level 1 is **400 points in 40 seconds**. Two players get
  40 seconds each (`icehockey_set_level_targets` 0x06398B).
- **Clock.** One second comes off every 0x78 = 120 ticks, and the tick counter +0x007 goes up by
  one each frame *(observed with `MYAC_WATCH=1607`)*, so a displayed second lasts about two real
  seconds by design. Each of the last nine seconds beeps (sfx 0x5D). At 0, once no score pop-up is
  showing and the puck is at rest, the time-up message runs (`icehockey_run_clock` 0x0639FE).
- **Moving.** Left/Right move the skater 6 px, on a new press or every frame after 9 frames held,
  within x 0–0x104 (`icehockey_skater_input` 0x061324).
- **Shooting.** A starts a shot (*observed*: +0x035 = 1 for 7 frames after each A press). The swing
  power +0x037 is set from `icehockey_tap_power` 0x0600D9 (called at 0x06154D), which copies and
  sums tap counters of key index 0x0A (`icehockey_count_button_taps` 0x060027) but then always
  returns **6**: `R1 = 6` at 0x060115 is followed by a jump to the exit at 0x060116, so the
  if-chain after it that would grade the taps 0–9 never runs *(code, seventh pass)*. So shot power
  does not depend on tapping. *(observed)* With A held for 30 frames at a time
  (`MYAC_WATCH=1637`), +0x037 was written with 6 at 0x06158F on every shot (frames 431, 551, 671,
  791, 911), then the same frame with 0x1E at 0x0616DA (what that second write means was not
  traced). At swing frame 0x0A the stick hits the puck if it is within 0x12 px across and 5 px
  down of the stick; its speed comes from the power plus rand(10), with sfx 0x60
  (`icehockey_hit_puck` 0x06233D).
- **Serving.** While the clock runs a new puck comes in at speed 0x40 + (level + 1) × 0x40 / 10; a
  serve counter sends it from the left six times, then from the right
  (`icehockey_serve_puck` 0x06267A).
- **Points.** A puck that reaches the opponents scores 25, 100 or 200 points with a reaction from
  the opponent (`icehockey_puck_vs_opponents` 0x062798; which case is a save and which a goal is
  not pinned), and the goal test in `icehockey_move_puck` 0x062CD9 adds points as well. Score
  pop-ups come in six kinds, 25, 50, 100, 200, 400 and 800 (`icehockey_add_score` 0x064C17).
- **Messages.** After a message, the game goes to the next level (+0x014 + 1 with new targets),
  retries, hands over to the next player, or exits (`icehockey_run_message` 0x06426E).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the skater *(observed)* |
| A | shoot *(code, 0x061324; observed: the shot flag is set on each press)* |
| B, Up | no effect seen; the skater routines read only Left, Right, A and the tap key 0x0A *(code)* |

Tapping does not change the shot: the power is always 6 (see *Rules*) *(code, observed)*.

## Settings screen

Title "ICE HOCKEY SETTINGS" *(observed)*: **CHOOSE CHARACTER**, four heads (red cap, blue cap,
orange, green cap; the same four heads as on the Bowling and Curling screens). The selected head
is drawn larger. A starts the game.

The choice changes the colours in play: after choosing the green head the skater wore a green
helmet and the defenders red shirts; with `-c 29` (no settings) the skater wore a red helmet and
the defenders teal shirts *(observed)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x09847F (bank 0);
the game reads RAM 0x0001 at 0x0601C9 (bank 3). Same marker scheme as Tennis.

## Screens and modes

Settings → LEVEL 01 / START! → play *(observed)*. Time-up and level-clear screens were not reached.
The phases are +0x001: 0 set-up, 1 intro message, 2 message, 3 play, 4 swing
(`icehockey_update` 0x063C0C) *(code)*.

## Graphics

*(observed)* A rink seen from behind the skater, with blue side boards forming a V towards the
goal, a red-framed goal, a colourful band of lights and balloons along the top, and sprites for
the skaters, goalkeeper, pucks and HUD.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 29`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 256 distinct sprite images (2-bpp 2, 4-bpp 80,
6-bpp 174; most common sizes 64×64 (33), 32×32 (26), 32×16 (26)), 0 layer images and 14
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input. No layer image was recorded at all; the playfield may be built from sprites *(inferred, not
checked)*.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* A sample at the start (wave 0x16B443, about
113 frames), two short samples once (0x18015B, 0x180571), and otherwise almost nothing: in a
43 s run only four distinct samples started, and the recorded level stayed low and flat. With the
current build (`-c 29 -f 2700`, with or without A every 40 frames): 2–4 starts per 300 frames,
only 0x16B443 once and 0x122951.

No music by design *(inferred)*: the game never calls `spu_music_start` (a break there is never
hit in 2 000 frames) and leaves the beat counter off *(observed)*. Its only steady sound is wave
0x122951, an 8-bit PCM clip of about 2.9 s restarted by software each time it ends (about every
177 frames) and very quiet (byte values 112–138 only), which looks like crowd ambience
*(inferred)*. Details in [docs/spu.md](../../docs/spu.md) §7.

## Unused content

Checked: all four characters are selectable and change the colours in play.

**Graded shot power** *(code, seventh pass)*: `icehockey_tap_power` 0x0600D9 adds up the tap
counters and then returns 6 at once; the if-chain at 0x060118–0x0601AF that would turn the taps
into a power of 0–9 sits after that jump and can never run. It looks like a tap-for-power feature
switched off; nothing on screen shows it. See
[Games: unused content](../unused-content-games.md).

Nothing confirmed. The dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) lists one unreached 473-word routine in bank 3 (0x060F43) that draws sprites through the record at [0x2184] *(code)*. None of it was run, so whether it draws anything is not known; see [Games: unused content](../unused-content-games.md).

## Notes for ports

- Logic every frame (wait argument 1).
- Bank 3 keeps the catalog number in RAM 0x2155.
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code, bank 3)* `icehockey_main` (0x065060) is the per-frame handler; `icehockey_init`
(0x0608E3) runs on entry; `icehockey_handle_fade_request` (0x0612EE) runs fade requests from the
game record at [0x2184].

| Routine or RAM | Address | Role |
|---|---|---|
| `icehockey_update` / `icehockey_draw` | 0x063C0C / 0x064DC1 | per-frame logic (phase switch, table 0xCA37) / drawing |
| `icehockey_read_handoff` | 0x0601B3 | players, characters and option word from the settings screen |
| `icehockey_set_level_targets` | 0x06398B | target and seconds per level (table 0xC9CF) |
| `icehockey_run_clock` | 0x0639FE | one second per 120 ticks; beeps for the last nine seconds |
| `icehockey_update_skater` / `icehockey_skater_input` | 0x06173C / 0x061324 | skater: move 6 px, A starts a shot |
| `icehockey_count_button_taps` / `icehockey_tap_power` | 0x060027 / 0x0600D9 | tap counters of key 0x0A / swing power, always 6 (graded chain 0x060118–0x0601AF unreachable) |
| `icehockey_skater_swing` / `icehockey_hit_puck` | 0x0614E3 / 0x06233D | the swing / the stick meets the puck |
| `icehockey_serve_puck` / `icehockey_move_puck` | 0x06267A / 0x062CD9 | new puck / puck motion and goal test |
| `icehockey_update_opponents` / `icehockey_puck_vs_opponents` | 0x061900 / 0x062798 | goalkeeper and defenders |
| `icehockey_add_score` | 0x064C17 | points and score pop-ups |
| `icehockey_show_message` / `icehockey_run_message` | 0x063B14 / 0x06426E | messages and what follows them |
| `icehockey_draw_hud` | 0x063E51 | SCORE, GOAL and clock |
| `icehockey_sort_records` / `icehockey_project` | 0x0605E5 / 0x06075B | draw order / screen position |
| [0x2184] + 0x005 / + 0x007 | RAM 0x1605 / 0x1607 | seconds left / clock ticks |
| [0x2184] + 0x010 / + 0x012 / + 0x014 | RAM 0x1610 / 0x1612 / 0x1614 | target / score / level (0-based) |

## Open questions

- Which button is key index 0x0A, whose taps are counted (they no longer change the power), and
  which of the 25/100/200 point cases is a goal. (A takes the shot *(code, observed)*.)
- What the value 0x1E written to +0x037 at 0x0616DA after the power 6 is for.
- (Answered: the slow clock is deliberate, 120 ticks per displayed second at one tick a frame
  *(code, observed)*.)
