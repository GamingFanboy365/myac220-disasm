# Up Stairs (UP STAIRS)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 37 |
| Program ID | 0x03 |
| Flash bank | 0 (the menu bank) |
| Menu path | Mini Game → TABLE, entry 5 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 37` |

A climbing game: a boy runs to and fro on ledges in front of a yellow wall, and the player times charged
jumps to go higher *(observed)*. The scheme matches NS-Tower (Nagi-P Software, 1996), where the hero walks
by himself, a held key sets the jump height, and the tower has conveyors and springs (checked with a web
search: [Macintosh Repository, NS-Tower](https://www.macintoshrepository.org/4547-ns-tower)); no link
between the two was checked. The descending counterpart in this collection is [100 Floor](015-100-floor.md).

Program 0x03 is shared with 9 other games: [Baseball](011-baseball.md), [Super Memory](016-super-memory.md), [Sub Warfare](019-sub-warfare.md), [Bowling](021-bowling.md), [Table Tennis](022-table-tennis.md), [Color Stone](026-color-stone.md), [Darts](027-darts.md), [Basketball](028-basketball.md), [Gobang](035-gobang.md). In bank 0 the menu's own main loop
(0x0A1576) dispatches the menu and all of these games by screen number *(code)*.

Code entry points *(code, bank 0)*:

- The menu's screen dispatcher (table 0x8194, [docs/menu.md](../../docs/menu.md)) sends screen 37 to
  0x0A1882, which calls **`upstairs_main` (0x0A5F47)**, then `menu_draw_battery`, sets 0x1FEE
  (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0A6E50) with
  argument 2 (call at 0x0A188B): game logic runs every second frame (30 times a second).
- Screen 137 (the twin) points to 0x0A1890, which runs no game; it copies the return screen
  [0x215B] to [0x2150] and calls `exit_to_catalog`.

## Gameplay

*(observed)*

- HUD: **LIFE** with five hearts (top left), **FLOOR 000** (top right). "START" banner.
- Ledges, some of them grey conveyor belts with arrows, stand at several heights. The boy walks along a
  ledge and turns by himself.
- Holding A drew a small bar over the boy's head; on release (frame 300) he jumped. He caught a pink
  balloon that was rising past and rode it up; the screen scrolled and FLOOR counted 001 → 005 by
  frame 900, then he let go and landed on a ledge.
- No heart was clearly lost in 1 300 frames.
- **Left and Right do nothing.** Three 500-frame runs, one with no input, one with Left held and
  one with Right held from frame 200 to 500, gave the same boy x position [0x160B] at every frame
  (0xD9 at frame 218, 0x89 at 298, 0x39 at 378, 0x4F at 456) and the same turn ([0x160D] 3 → 2 at
  frame 404) *(observed)*. The Denver list's "left/right to move" does not apply to this version.

### Rules

*(code, bank 0, fourth pass)*

- **Walking:** the boy walks 2 pixels a frame by himself and turns at the screen sides (x 0x20 and
  0x11E). Only A is read in play (`upstairs_update_boy` 0x0A30B0).
- **Jumping:** while A is held the charge bar swings 0..0x11; on release the jump speed comes from
  the charge, +2 (+4 from a kind-8 ledge, the higher jump) (`upstairs_jump_input` 0x0A339B).
- **Ledges** come in kinds 6–0x0A: kinds 6 and 7 are conveyors (the boy's step becomes +1/−3 or
  +3/−1), kind 8 gives a higher jump, and landing on **kind 9 costs one heart** (2 life points)
  (`upstairs_fall` 0x0A32BC). Higher up more kinds appear: the random choice widens as the floor
  passes 14, 29 and 79 (`upstairs_random_ledge_kind` 0x0A06CD). Walking off the end of a ledge
  starts a fall (`upstairs_check_ledge_edge` 0x0A3745).
- **Life:** [0x1613] runs 0–10, two points per heart. **Falling off the bottom** of the screen
  costs all of it (`upstairs_lose_life(10)`), which ends the game.
- **Floors:** every 100 pixels climbed the floor counter goes up by one, and a life point may be
  given back while life is below 10 (`upstairs_add_climb` 0x0A3442; the exact rule for the life
  point is *inferred*).
- **Balloon:** touching the rising balloon makes the boy ride it (sfx 0x10); while he rides at the
  top the world scrolls 2 pixels a frame and the floors count; after **400 ticks** it pops (sfx
  0xC1) (`upstairs_catch_balloon` 0x0A3693, `upstairs_ride_balloon` 0x0A7090). A new balloon starts
  at a random x at the bottom (`upstairs_spawn_balloon` 0x0A706A).
- **Moving ledges** *(sixth pass)*: ledges are 4-word records in a RAM list (+1 y, +2 kind), eight
  at the start (`upstairs_init_ledges` 0x0A0764). When the top ledge scrolls away it is reused at
  the bottom with a new kind and position (`upstairs_recycle_ledge` 0x0A0962), and with rand(3)
  it may become one of the two moving ledges [0x1626]/[0x1627] (`upstairs_pick_moving_ledge`
  0x0A0AD9). Those shift by one pixel one way for 45 frames of the timer [0x1612] and back for the
  next 45 (`upstairs_move_ledges` 0x0A08D9). A second list of four records with rand(4) values
  scrolls with the ledges (`upstairs_init_side_objects` 0x0A0BF4); what it shows was not checked.
- **Ranking:** at game over the floor reached goes into a five-entry ranking of floors
  (0x1631–0x1635) with "new" markers (0x162C–0x1630); the new entry is marked
  (`upstairs_rank_floor` 0x0A6EF8). These are the words `upstairs_init` fills from a ROM table, so
  the ranking starts from preset floors and is kept only in RAM *(inferred)*.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives left/right to move and the aim as saving up power for jumps to reach higher levels.

## Controls

| Button | Action |
|--------|--------|
| A | hold to charge, release to jump *(observed)* |
| Left / Right | nothing: the boy walks and turns by himself *(observed: same path with Left or Right held as with no input; code: only A is read)* |
| B, Up, Down | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

START → play *(observed)*. No game over was reached in play. In code the state [0x1600] is 0 new
game, 1 ready (START animation for 60 frames), 2 play, 3 lost (sound 0x13, 60 frames, fade-out), 4
end screen. Play continues while the counter [0x1613] is above 0; it starts at 10, so two points
per heart *(inferred from the five hearts)*. On the end screen A starts a new game and B returns to
the menu *(code, bank 0, `upstairs_state_new_game` 0x0A5EC7, `upstairs_state_play` 0x0959CD,
`upstairs_state_game_over` 0x0A6E91)*.

## Graphics

*(observed)* A wall of yellow tiles with graffiti, grey pavement at the bottom; metal ledges and conveyors; pink balloons on green strings.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 37 -f 2400`, no input)* Sample starts per 300 frames: 73, 81, 102, 101, 97, 76, 91, 88;
9 distinct waves; most started: 0x1914B4, 0x16E1AA, 0x191736. The three most started waves are the same as in [100 Floor](015-100-floor.md) (also bank 0), so both probably play the same tune *(inferred)*. No drop-out.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

### Code map

*(code, bank 0)*

| Routine or RAM | Address | Role |
|---|---|---|
| `upstairs_main` | 0x0A5F47 | per-frame handler (screen 37) |
| `upstairs_init` | 0x0A5E10 | fills 0x162C/0x1631 from a ROM table |
| `upstairs_state_new_game` | 0x0A5EC7 | state 0 |
| `upstairs_state_ready` | 0x096372 | state 1 |
| `upstairs_state_play` | 0x0959CD | state 2 |
| `upstairs_state_lost` / `upstairs_state_game_over` | 0x096440 / 0x0A6E91 | states 3 / 4 |
| [0x1600] | RAM | state 0–4 |
| [0x1613] | RAM | life counter, 10 at start; 0 ends the game |
| `upstairs_update_boy` / `upstairs_jump_input` | 0x0A30B0 / 0x0A339B | walking by himself; A charge and jump |
| `upstairs_fall` / `upstairs_land` | 0x0A32BC / 0x0A347D | falling, bottom = all life, kind-9 ledge −2 |
| `upstairs_add_climb` / `upstairs_lose_life` / `upstairs_add_life` | 0x0A3442 / 0x0A3376 / 0x0A335B | floors every 100 px; life |
| `upstairs_catch_balloon` / `upstairs_ride_balloon` | 0x0A3693 / 0x0A7090 | balloon ride, 400 ticks |
| `upstairs_random_ledge_kind` | 0x0A06CD | more ledge kinds past floors 14, 29, 79 |
| [0x160B] / [0x160C] / [0x160D] | RAM | boy x / y / walk direction (2 right, 3 left) |
| [0x161A] | RAM | floor |
| `upstairs_init_ledges` / `upstairs_scroll_ledges` / `upstairs_recycle_ledge` | 0x0A0764 / 0x0A082F / 0x0A0962 | the ledge list: 8 records, scrolled and reused |
| `upstairs_move_ledges` / `upstairs_pick_moving_ledge` | 0x0A08D9 / 0x0A0AD9 | two ledges moving back and forth, 45 frames each way |
| `upstairs_place_ledge` | 0x0A0B09 | new ledge position from its kind |
| `upstairs_init_side_objects` / `upstairs_scroll_side_objects` | 0x0A0BF4 / 0x0A0C92 | a second list of 4 records (not identified) |
| `upstairs_rank_floor` | 0x0A6EF8 | five-entry floor ranking at game over |
| [0x1623] / [0x1624] | RAM | ledge list head / tail |
| [0x1626] / [0x1627] | RAM | the two moving ledges |
| 0x1631–0x1635 / 0x162C–0x1630 | RAM | ranking floors / "new" markers |

## Open questions

- What the kind-0x0A ledge does, and what each ledge kind looks like.
- What the second list of four records (`upstairs_init_side_objects`) draws, and where the floor
  ranking is shown.
- (Answered: a kind-9 ledge takes a heart and falling off the bottom takes all; Left/Right do not
  steer *(observed)*.)
