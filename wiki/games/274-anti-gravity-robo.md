# Anti Gravity Robo

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 274 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 21 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 274` |

A platform game in space with reversible gravity: a small yellow robot moves over metal blocks
and picks up gems *(observed)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), Cafeteria, Iq Cow, Silversphere, Water Rescue, [Piggy Golf](275-piggy-golf.md), Heroboy, Bomb Chain Unlimited, Block Squad, Overmaze, Seven, Move Squares, Four Boxes, [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), Throw The Coins, [Horse Racing](286-horse-racing.md), Puzzle Ball. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 274 at 0x0B3BB5 calls **`antigravityrobo_main` (0x070000)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 1: game logic runs every frame.
- The twin case 374 at 0x0B3BC3 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD: **LEVEL 1** at the top left, **TIME** counting **up** from 1 in the middle, **SCORE
  00000** at the top right.
- The robot starts on a stack of grey metal blocks at the left. Further blocks form platforms
  along the bottom, one with a spiked tripod on it. An orange hexagonal gem floats in the middle,
  a green orb sits at the right, a red cube at the right edge.
- After A the robot rose off the top of the screen; the screen faded to black and the robot
  restarted at its start point (frames 400–480). The same fade happened at frames 2000 and 2200 in
  the generic run. In code A **flips gravity** (the robot is moved 55 pixels and then falls
  the other way), and leaving the screen restarts the same level; there are no lives, so a fall only
  costs time (`antigravityrobo_fall` 0x0717FD) *(code, bank 3)*.
- *(code)* Touching a hazard breaks the robot into four flying pieces and restarts the level.
  Walking off the right end of a level leads to the next; after **level 9** an all-clear banner
  shows and the game returns to the menu.
- No item was collected; the score stayed at 0.
- **Clock**: TIME went from 1 at frame 100 to 17 at frame 2600, and in another run one step
  took about 70 frames (4 at frame 300, 7 at frame 559). This was first put down to the
  emulator's clock; the code shows it is the game's own rate: TIME adds 1 when the frame counter
  is a multiple of 70 (`antigravityrobo_update_time` 0x0733BB), at a 1-frame wait *(code)*. Past
  9 999 a time-over banner ends the game.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to jump and B to switch the direction of gravity, and
describes collecting treasure while turning the world upside down.

*(code, bank 3, tenth pass)*

- Items (sprite 0xA7) add their value to SCORE [0x1652] with a floating pop-up
  (`antigravityrobo_collect_items` 0x0724BA, `antigravityrobo_score_popup` 0x072700); the values
  per item were not read.
- Springs bounce the robot with a per-level strength of 0x16–0x24 (sfx 0x14)
  (`antigravityrobo_springs` 0x0721D5); moving platforms in six motion kinds carry it
  (`antigravityrobo_moving_platforms` 0x071BE9).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | walk *(observed)* |
| A | flip gravity *(code, `antigravityrobo_player_input` 0x070EAD; observed: the robot rose until it left the screen)* |
| Up | jump; higher when held 6–9 frames *(code)* |
| B | not read by the input routine *(code)*; no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

The Denver overview puts the gravity switch on B and the jump on A; on this unit the code puts
the gravity switch on A and the jump on Up.

## Screens and modes

Play starts at once; a fade to black and restart after leaving the screen *(observed)*. In code:
play → next level (9 levels) → all clear → menu; hazard → pieces → restart; TIME past 9 999 →
time over → menu *(code)*.

## Graphics

*(observed)* A dark blue starfield, riveted grey metal blocks with yellow stripes; small sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 100–130 sample starts per 300 frames throughout. Most
started waves: 0x1AEA66, 0x1AE762, 0x1D13D0.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every frame (wait argument 1). TIME steps every 70 frames by design *(code)*.
- Bank 3 keeps the return catalog in RAM 0x2161.

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `antigravityrobo_main` / `antigravityrobo_init` | 0x070000 / 0x070055 | per-frame handler (table 0x00A3EB) / set-up on entry |
| `antigravityrobo_state_setup` | 0x0700CC | state 0: load level [0x162D] |
| `antigravityrobo_state_play` / `antigravityrobo_play_update` | 0x0733AF / 0x070E71 | state 1: one play frame |
| `antigravityrobo_player_input` | 0x070EAD | Left/Right walk, Up jump, A gravity flip |
| `antigravityrobo_fall` | 0x0717FD | gravity; off-screen → retry the level |
| `antigravityrobo_scroll_right` | 0x07168F | right end → next level; after level 9 all clear |
| `antigravityrobo_check_hazards` / `antigravityrobo_state_destroyed` | 0x0728DA / 0x0718CB | hazard hit → state 6, level restarts |
| `antigravityrobo_update_time` | 0x0733BB | TIME + 1 every 70 frames; past 9999 → state 4 |
| `antigravityrobo_state_next_level` | 0x073610 | state 2: next level or retry |
| `antigravityrobo_state_all_clear` / `_time_over` / `_quit` | 0x0736C7 / 0x07367A / 0x07365A | states 3, 4, 5 |
| [0x162B] / [0x162A] | RAM | state 0–6 / frames in the state |
| [0x162D] | RAM | level (9 levels) |
| [0x1630]–[0x1633] | RAM | robot position |
| [0x164C] | RAM | gravity: 0 down, 1 up |
| [0x1658] | RAM | TIME |
| `antigravityrobo_collect_items` / `antigravityrobo_score_popup` | 0x0724BA / 0x072700 | items add to SCORE, pop-up |
| `antigravityrobo_springs` / `antigravityrobo_moving_platforms` | 0x0721D5 / 0x071BE9 | springs / six kinds of moving platform |

## Open questions

- What each of the gem, orb and cube items is worth: all items add points to SCORE *(code)*, but
  the values were not read. (A is the gravity switch, Up the jump, and the 70-frame
  TIME step is the game's own *(code)*.)
