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
  with more touches wins it (`fencing_touch_result` 0x048195, `fencing_time_up` 0x047084). The
  **third bout** is sudden death with a 1:00 clock: the first touch wins (`fencing_bout_setup`
  0x04A00E). The code has a second-player key reader (key codes 0x10–0x13) for a two-player mode
  *(code)*; how it is started was not traced.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | move the player's fencer along the strip *(observed: it stepped right during Right and back during Left)* |
| A | attack (lunge) *(observed: the player's points were scored while A was being pressed)* |
| B | a fencer action of its own, read with A *(code, `fencing_control` 0x049F9B)*; what it does on screen was not determined (perhaps parry *(inferred)*) |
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
| `fencing_bout_setup` | 0x04A00E | start positions, touches 0, clock 3:00 (third bout 1:00, sudden death) |
| `fencing_read_keys` / `fencing_read_keys_p2` | 0x049168 / 0x049216 | Left/Right, A, B (Up/Down not read) |
| `fencing_match_command` / `fencing_control` | 0x04936F / 0x049F9B | key sequences (table 0xDAAB), else A, B, move |
| `fencing_cpu_control` | 0x0485DA | computer fencer by distance and chance |
| `fencing_touch_result` | 0x048195 | 15 touches (or any in sudden death) ends the bout |
| `fencing_update_clock` / `fencing_time_up` | 0x0470F7 / 0x047084 | clock; at 0:00 more touches wins |
| [0x172E] | RAM | state: 0 set-up, 1 bout, 0x5A between bouts |
| 0x162A / 0x16AC | RAM | player / computer (or 2P) fencer records, 0x82 words |
| [0x1683] / [0x1705] | RAM | touches scored |
| [0x1737]:[0x1738] / [0x1735] / [0x173E] | RAM | clock min:s / bout number / sudden death |

## Open questions

- What B does on screen (parry?), and what the key sequences do. Up/Down are not read, and a bout
  ends at 15 touches or 3:00 *(code)*.
- Is the computer's character random or fixed per player choice?
- Do the star ratings change anything in play?
