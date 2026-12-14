# Fencing

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 20 |
| Program ID | 0x43 |
| Flash bank | 4 |
| Menu path | Main menu carousel, entry 16 of 19. The carousel opens the settings screen first |
| Settings screen | catalog slot 120 (program 0x01, the menu, in bank 0) |
| Start the game directly | `myac220emu ROM -c 20` |
| Start at the settings screen | `myac220emu ROM -c 120` |

A one-on-one bout against the computer on a fencing strip, seen from the side. Program 0x43 is
shared with Run and Racing.

Code entry points *(code, bank 4)*:

- Start-up copies the catalog number to RAM 0x214F at 0x090E64; getter 0x09211F.
- The dispatcher at 0x08E1E2 (limit 0x14C, table at CPU 0x8194) sends slot 20 to 0x08E1FF, which
  calls **0x04A0E7** and then the frame wait 0x03FFB8 with argument 1 (logic every frame).
- Settings: slot 120 → 0x0A1749 → **0x086614** in bank 0.

## Gameplay

*(observed)*

- The player's fencer stands on the left, the computer's on the right. The HUD at the top centre is
  a winged badge with both fencers' heads, **1P** and **COM** scores (two digits each) and a clock
  that starts at **03:00**.
- "EN GARDE!", then "ALLEZ!", and the clock starts.
- Touches score a point: a yellow spark is drawn at the hit. In one run the score went 1P 01–COM 01,
  then 03–02, then 05–02 while A was pressed often and Right was held.
- The clock counted 33 s in about 1 950 frames, i.e. real time at 60 frames per second.
- The end of the bout (time-out or a target score) was not reached in 2 400 frames.
- *(code, bank 4)* A bout ends at **15 touches** or when the 3:00 clock runs out; then the fencer
  with more touches wins it (`fencing_touch_result` 0x048195, `fencing_time_up` 0x047084). A won
  or lost bout ends the match: sfx 0x97 for a win, 0x98 for a loss, then the game goes on to the
  next catalog screen (`fencing_seq_bout_end` 0x047681). Only a **drawn** bout (equal touches at
  time-up, result [0x1735] = 2 from `fencing_seq_time_up` 0x047A2C, sfx 0x95) is followed by another
  bout, which has a 1:00 clock and is sudden death: the first touch wins (`fencing_bout_setup`
  0x04A00E). An earlier reading here said the *third* bout is sudden death; that was wrong.
  *(Observed: with the clock poked to 0:03 at frame 600 and the touches 0–0, time ran out at frame
  735, [0x1735] became 2 at 736, and at frame 1117 a new bout started with the sudden-death flag
  [0x173E] = 1 and the clock at 1:00; the computer's first touch then ended it at frame 1742 with
  [0x1735] = 0.)* The code has a second-player key reader (key codes 0x10–0x13) for a two-player mode
  *(code)*; how it is started was not traced.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk forward / back relative to the way the fencer faces (Right is forward when facing right) *(observed: it stepped right during Right and back during Left; code, `fencing_walk_forward` 0x049B2A / `fencing_walk_back` 0x049BC5)* |
| A | a straight thrust, the blade held out (action 6) *(observed by the eighth naming pass; code, `fencing_press_a` 0x049DF9)* |
| B | a slash: the blade swings up and over with a yellow trail (action 9) *(observed by the eighth naming pass; code, `fencing_press_b` 0x049C60)* |
| Left/Right sequences | special moves looked up in a key-sequence table (0xDAAB) *(code)* |
| Up / Down | not read by the game *(code, `fencing_read_keys` 0x049168)* |

## Settings screen

Title "FENCING SETTINGS" *(observed)*:

- **CHOOSE OPPONENTS**: one character at a time in a frame, changed with Left/Right, with four star
  ratings. In cursor order:

  | Character (cap / shirt) | Attack | Defense | Move | Speed |
  |-------------------------|--------|---------|------|-------|
  | red cap, light blue shirt | 4 | 3 | 4 | 4 |
  | purple cap, pink shirt | 3 | 3 | 5 | 3 |
  | blue cap, green shirt | 4 | 4 | 4 | 4 |
  | orange cap, yellow shirt | 3 | 4 | 5 | 5 |

- **CHOOSE DIFFICULTY**: EASY / MEDIUM / HARD.
- Footer: SELECT, A OK, B BACK.

Despite the label "CHOOSE OPPONENTS", the choice sets the **player's** fencer: with the purple
character chosen, the 1P fencer (left, and the 1P head on the HUD) was purple and the computer's
was red. With `-c 20` the player is red and the computer blue *(observed)*.

The four star sets, in the same cursor order, are the same as on the Boxing settings screen (see
[045-boxing.md](045-boxing.md)) *(observed)*.

Hand-over *(code)*: the settings code writes the 0x0378 marker to RAM 0x0001 at 0x08756A (bank 0);
the game reads RAM 0x0001 at 0x048831 (bank 4).

## Screens and modes

Settings → EN GARDE! → ALLEZ! → bout *(observed)*. The fencers go back to their lines after a touch
(*inferred* from the positions in the frames after each spark). No result screen was reached.

## Graphics

*(observed)* A side view of a white strip on a blue base, with a dark stadium wall, a
pink-and-yellow ribbon decoration and a crowd above. The fencers are cartoon figures with caps,
masks pushed up, and long thin blades drawn as lines.

*(observed, harvest)* A 1 700-frame harvest run (`-H`, `-c 20`, A pressed every 40 frames from frame
200, with short Left, Right and Up holds) recorded 366 distinct sprite images (2-bpp 90, 4-bpp 74,
6-bpp 202; most common sizes 64×32 (82), 64×64 (45), 64×16 (43)), 128 layer images and 2
meta-sprites. The run starts the game directly, so it covers only the screens reached with that
input.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* Sparse: 5–32 sample starts per 300 frames, most often wave
0x151232 (about 100 starts in 2 400 frames), plus 0x15378E, 0x1276CE, 0x150BAE and 0x14FD06. No
continuous music track was seen.

## Unused content

None found yet. Checked: all four characters and the three difficulties are selectable. The
statistics are shared with Boxing (see above), and the "OPPONENTS" label does not match what the
choice does.

**A computer check that may never be used** *(candidate, ninth pass)*. `fencing_cpu_check_record`
(0x04855E) returns 1 when a record at 0x174B + 0x41 × [0x1631] has +5 set, the fencers are more
than 0x81 apart and the record's +2 lies 0x64–0x95 in front of the computer fencer; the computer
then skips its B attack and walks forward when the gap is over 0xDC (`fencing_cpu_control`
0x0485DA) *(code)*. That record overlaps the effect list at 0x1741 and [0x1631] stays 0, so it
looks like a check kept from other code *(inferred)*. The only call is at 0x048674, reached only
when a fencer record's word +0x50 is 1. *(observed)* A break on 0x04855E never stopped in a
1 500-frame bout (A at 300, Right held 320–600) or in a 3 600-frame bout with A and B taps and
alternating Left/Right holds every 60 frames. Not shown to be unreachable (what sets +0x50 was not
traced), so it is not listed on the unused-content page.

## Notes for ports

- Logic every frame (wait argument 1).
- The settings choice is the player's character, not the opponent's.
- Settings hand-over through RAM 0x0000 with markers 0x03E7 / 0x0378.

### Code map

*(code, bank 4)*

| Routine or RAM | Address | Role |
|---|---|---|
| `fencing_main` | 0x04A0E7 | per-frame handler; state [0x172E] |
| `fencing_clear_work_ram` / `fencing_init_graphics` | 0x048864 / 0x04A084 | set-up on entry |
| `fencing_bout_setup` | 0x04A00E | start positions, touches 0, clock 3:00 (1:00 and sudden death after a drawn bout) |
| `fencing_walk_forward` / `fencing_walk_back` | 0x049B2A / 0x049BC5 | forward / back key held: action 4 / 5 (formerly `fencing_start_a_action` / `_b_action`) |
| `fencing_press_a` / `fencing_press_b` | 0x049DF9 / 0x049C60 | thrust (action 6) / slash (action 9) |
| `fencing_check_hits` / `fencing_touch` / `fencing_blades_clash` | 0x049710 / 0x0494F9 / 0x049587 | attack boxes against the opponent; a touch (freeze 8 frames, 60 frames no-hit) or a blocked blade (sfx 0x90 / 0x91) |
| `fencing_score_touch` | 0x04949E | touches + 1; 15th touch or any in sudden death ends the bout |
| `fencing_seq_bout_start` / `fencing_seq_time_up` / `fencing_seq_bout_end` | 0x04751D / 0x047A2C / 0x047681 | EN GARDE / ALLEZ banners; time-up result; win, loss or draw (a draw starts another bout) |
| `fencing_cpu_walk` / `fencing_cpu_attack` | 0x0484AC / 0x0484FE | computer walks forward or back at even chance; attacks |
| `fencing_read_keys` / `fencing_read_keys_p2` | 0x049168 / 0x049216 | Left/Right, A, B (Up/Down not read) |
| `fencing_match_command` / `fencing_control` | 0x04936F / 0x049F9B | key sequences (table 0xDAAB), else A, B, move |
| `fencing_cpu_control` | 0x0485DA | computer fencer by distance and chance |
| `fencing_touch_result` | 0x048195 | 15 touches (or any in sudden death) ends the bout |
| `fencing_update_clock` / `fencing_time_up` | 0x0470F7 / 0x047084 | clock; at 0:00 more touches wins |
| [0x172E] | RAM | state: 0 set-up, 1 bout, 0x5A between bouts |
| 0x162A / 0x16AC | RAM | player / computer (or 2P) fencer records, 0x82 words |
| [0x1683] / [0x1705] | RAM | touches scored |
| [0x1737]:[0x1738] / [0x1735] / [0x173E] | RAM | clock min:s / bout result (1 player 1 won, 0 lost, 2 drawn) / sudden death |

## Open questions

- What the key sequences do. (Answered: B is a slash, not a parry; sudden death follows a drawn
  bout.) Up/Down are not read, and a bout
  ends at 15 touches or 3:00 *(code)*.
- Is the computer's character random or fixed per player choice?
- Do the star ratings change anything in play?
