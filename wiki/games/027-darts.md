# Darts

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 27 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Main menu carousel, entry 6 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 127 (program 0x01, the menu) |
| Start the game directly | `myac220emu ROM -c 27` |
| Start at the settings screen | `myac220emu ROM -c 127` |

Darts at a board on a pub wall, with a 301 or 501 count-down event.

Code entry points *(code, bank 0)*: dispatch slot 27 → 0x0A17DF, which calls **0x0A6386**
(per-frame routine) and then the frame wait 0x0A6E50 with argument 1 (every frame; 384 catalog
reads in 400 frames *(observed)*). Settings slot 127 → 0x0A17ED → **0x09D098**.

## Gameplay

*(observed)*

- "1p play" is shown, then a large dart sweeps around the board while a small yellow cross-hair on
  the board marks the aim.
- A POWER gauge at the bottom fills and empties.
- A thrown dart sticks in the board and its score is shown in the 1P box (a 17 was hit in one run;
  the box then read "1P: 17").
- Two score boxes, **1P** and **2P**, each start at 301 (the default event). Who plays 2P (the
  computer or a second human taking turns) was not seen.
- Three spare darts lie at the bottom left.

### Scoring

*(code, bank 0, fourth pass)*

- **Sectors:** the sector comes from the angle of the dart seen from the board centre (0xA0, 0x5D),
  in the order 6, 10, 15, 2, 17, 3, 19, 7, 16, 8, 11, 14, 9, 12, 5, 20, 1, 18, 4, 13
  (`darts_score_dart` 0x073B6F). That is the same cyclic order as the standard dartboard (20, 1,
  18, 4, 13, 6, 10, … clockwise from the top; [OEIS A003833](https://oeis.org/A003833)), started
  at the 6 on the right.
- **Rings** by the distance from the centre in pixels: under 2 the bull (**50**), under 5 the outer
  bull (**25**), 21–24 **triple**, 36–39 **double**, 40 or more a **miss** (0); anything else is
  the plain sector value.
- **Counting down:** each dart's sector × multiplier is added to the turn total and to the
  player's dart slot, with sfx 0x8A for a double or triple; when the total reaches the score left,
  the score is set to 0 (`darts_apply_score` 0x073E51). No double-out rule and no "bust" was seen
  in that routine, so reaching or passing zero by any dart seems to finish *(inferred: the finish
  path was not read in full)*.

## Controls

| Button | Action |
|--------|--------|
| A | starts the power gauge; a throw happened when A was held for about 60 frames and released (frames 540–600 after a tap at 500). Shorter presses, and a 40-frame hold, did not throw *(observed)*. The exact rule is not known |
| Left, Up | no visible effect during the aim *(observed, short tests)* |

## Settings screen

Title "DARTS SETTINGS" *(observed)*: **SELECT EVENT** with two lines, **301** and **501**. Up/Down
move the highlight; Right does nothing. A starts the game.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x09D879; the game
reads RAM 0x0001 at 0x0A627F (same marker scheme as Tennis). The game sets the starting score
[0x1605] to 301 or 501 (0x12D / 0x1F5) and the number of players [0x1606] from the block; with no
block it uses 301 and 2 players *(code, bank 0, `darts_read_handoff` 0x0A626A)*. Each player record
starts with that score (`darts_player_init` 0x07253D). Settings page 2 also exists in code
(`darts_settings_draw_page2`); where the player count is chosen on screen was not checked.

## Screens and modes

Settings → "1p play" → aim and throw *(observed)*. Turn change, checkout and the end of the game
were not reached in play. In code the game state [0x1601] is 0 play and 1 results; play runs a
sub-state [0x1602] (1–6, table 0xDA60) for aiming, scoring and end of turn, and moves to the results
when [0x160A] reaches 7 (`darts_play` 0x072802). On the results screen A (sound 0x3F) leaves to the
settings slot (catalog + 100) (`darts_results_input` 0x074155).

*(code, seventh pass)* The one-player results screen gives a rating of 0–3
(`darts_result_rating` 0x0740BD) from word 6 of the player record, taken to be the number of
rounds used *(inferred)*: in 301, 8 or fewer → 3, 9–10 → 2, 11–12 → 1, more → 0; in 501, 11 or
fewer → 3, 12–13 → 2, 14–15 → 1, more → 0. How the rating is shown was not seen.

## Graphics

*(observed)* A wooden pub wall with "DARTS" at the top, a dartboard with numbers, two black score
boards, bottles and glasses on a shelf, a large dart sprite used for aiming and flight, and the
POWER gauge drawn like a dart.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 27`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 66 distinct sprite images (2-bpp 6, 4-bpp 32,
6-bpp 28; most common sizes 64×64 (16), 8×16 (8), 16×16 (7)), 1 layer image and 2 meta-sprites. The
run starts the game directly, so it covers only the screens reached with that input.

## Sound

*(observed with `MYAC_SPU_TRACE=1` and `-a`)* Background music throughout: the recorded level stays
steady for the whole 35 s run, with many repeating samples from frame 15 (for example waves
0x16CA42, 0x171CD2, 0x175018). Throw and hit effects were not separated from the music.

## Unused content

None found yet. Checked: both events are selectable. The 2P score box is drawn in a one-player
start; whether a second human can play was not checked.

## Notes for ports

- Logic every frame (wait argument 1).
- The throw depends on how A is held and released, not on a single press *(observed)*. In code
  the throw phase [0x1619] steps 1 → 5: a new A press moves 1 → 2 and 2 → 3, releasing A moves
  3 → 4 and restarts the power gauge from 0, and a further press moves 4 → 5, which starts the dart's
  flight *(code, `darts_throw_input` 0x0725A3)*. The gauge [0x161D] steps up and down between 1 and
  15 every 3 ticks (`darts_power_gauge` 0x072DD3).
- Player 2 throws with key code 0x12 instead of A (key 4) *(code, `darts_throw_input`)*. No
  computer-player routine was found, so 2P is a second human *(inferred)*; key code 0x12 is not in
  the documented key table ([docs/memory-map.md](../../docs/memory-map.md)), so how it is pressed on
  the one-pad unit is not known. Bowling uses the same scheme: its player-2 helpers read key codes
  0x10 Left, 0x11 Right, 0x12 A and 0x13 B where player 1 uses 2, 3, 4 and 5 (bank 0,
  `bowling_key_a` 0x0232C2 … `bowling_key_b` 0x02333D) *(code)*, so 0x12 is "player 2's A".
- *(code, bank 0, ninth pass)* What the throw phases do on screen:
  - Phase 1: the aim mark (sprite 0x1B) and the hand circle the board at radius 53, one degree a
    frame, wrapping after 359 (`darts_phase_aim_circle` 0x072A85).
  - Phase 2: at the chosen angle the mark moves in and out between radius 0 and 0x34
    (`darts_phase_aim_radius` 0x072CA9).
  - Phase 5: every 15 ticks the hand shifts back and forth (`darts_phase_wobble` 0x072D7C).
  - Phase 6: every other tick the dart flies on a path bent by the gauge power [0x161D], with sfx
    0xAC as it leaves and 0xAD on arrival; scoring follows (`darts_phase_flight` 0x07300D).

  So the angle is set in phase 1, the distance from the centre in phase 2, and the gauge bends
  the flight; how far the bend moves the landing point was not worked out.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `darts_settings` / `darts_settings_write_handoff` | 0x09D098 / 0x09D865 | settings screen 127, hand-off block |
| `darts_main` | 0x0A6386 | per-frame handler (screen 27) |
| `darts_read_handoff` | 0x0A626A | start score and players |
| `darts_play` | 0x072802 | state 0: sub-states, drawing |
| `darts_throw_input` | 0x0725A3 | throw phases |
| `darts_power_gauge` | 0x072DD3 | gauge 1–15 |
| `darts_phase_aim_circle` / `darts_phase_aim_radius` | 0x072A85 / 0x072CA9 | phase 1 aim angle (radius 53, 1° a frame) / phase 2 aim radius 0–0x34 |
| `darts_phase_wobble` / `darts_phase_flight` | 0x072D7C / 0x07300D | phase 5 hand wobble / phase 6 flight bent by the gauge (sfx 0xAC, 0xAD) |
| `darts_score_dart` / `darts_apply_score` | 0x073B6F / 0x073E51 | sector and ring; count down, cut to 0 at the end |
| [0x1620] / [0x161F] / [0x1621] | RAM | sector / multiplier / turn total |
| `darts_results` | 0x0741F1 | state 1 |
| [0x1601] / [0x1602] | RAM | game state / play sub-state |
| [0x1605] | RAM | starting score (301/501) |
| [0x1606] / [0x1607] | RAM | players (1/2) / current player |
| [0x160C] | RAM | current player record (records at 0x1627, 7 words: score, …) |
| [0x1619] | RAM | throw phase 1–5 |
| [0x161D] | RAM | power gauge |
| `darts_result_rating` | 0x0740BD | results rating 0–3 by rounds used |
| `darts_results_anim_1p` / `darts_results_anim_2p` | 0x0741FF / 0x074661 | results animation for one or two players |
| `darts_count_key0a_states` | 0x072E30 | counts states of the undocumented key 0x0A (0x18 for player 2) |
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

## Open questions

- How much the gauge bends the flight away from the aim point. (Partly answered: the aim angle
  and radius are chosen in phases 1 and 2 and the gauge power bends the flight *(code, ninth
  pass)*; the press/release sequence is under Notes for ports.)
- How player 2's key code 0x12 (player 2's A) is produced on the unit.
- Whether passing zero really finishes the game without a bust (the score is cut to 0 in code;
  the rest of the finish path was not read).
