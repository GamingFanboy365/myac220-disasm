# Piggy Golf

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 275 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → SPORT, entry 16 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 275` |

A side-view mini-golf puzzle: a pig with a club hits a white ball along curved green fairways
and pipes towards a flagged hole *(observed)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), [Cafeteria](270-cafeteria.md), Iq Cow, Silversphere, [Water Rescue](273-water-rescue.md), [Anti Gravity Robo](274-anti-gravity-robo.md), [Heroboy](276-heroboy.md), Bomb Chain Unlimited, Block Squad, Overmaze, Seven, Move Squares, Four Boxes, [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), Throw The Coins, [Horse Racing](286-horse-racing.md), Puzzle Ball. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 275 at 0x0B3BCB calls **`piggygolf_main` (0x05BAF5)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 375 at 0x0B3BD9 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD box at the bottom left: **Level = 1** and **Hits = 0/1**. The second number is probably par
  for the hole *(inferred)*; the first counts strokes.
- The course is a maze of green tiled blocks with red-and-yellow rails, a palm-like tree, and a
  flag on a lower ledge at the bottom left. The ball starts at the top left.
- Before each shot an arrow in front of the pig shows the aim; the pig then swings and the ball
  rolls. A spiral swirl marks where the pig is placed for the next shot. The arrow turns only with
  Left/Right *(re-checked: with no direction input the aim [0x1635] stayed at 0x14 from frame 1 to
  the shot; the earlier wording "swings through angles" came from a run with Left/Right holds)*.
- *(observed)* A held from frame 400 to 440 filled the power counter 1, 2, 3 … one step every
  second frame; on release the pig swung (pig state 1 at frame 442) and the ball went into the
  hole on hole 1 (phase 2 at frame 840). A scorecard followed at once with the hole numbers
  **1–10**, a second row **1 2 3 4 6 7 9 10 11 12** (the table at RAM 0x2170) and the hits row
  **1 0 0 …**, and a pig with a **COMPLETED !** banner.
- In the generic run the ball went along the top rail, down to the middle ledge and back, and
  Hits reached 12/1 by frame 2600 without holing out.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to adjust the angle and A to confirm, and says the player only has to
set the strength and angle, with obstacles along the way.

### Rules

*(code, bank 3, fourth pass)*

- **Shot:** holding A makes the power counter run through 0..26 (shown as the gauge); letting go
  swings with that power (`piggygolf_pig_input` 0x05A34D). The ball's speed is the aim direction
  scaled by the power, sfx 0x15, and each shot adds one hit (`piggygolf_hit_ball` 0x059CE8).
- **Aim:** Left/Right step the aim angle, with a 16-tick repeat while held; passing angle 13/14
  turns the pig round to the other side of the ball (`piggygolf_set_pig_facing` 0x059E2E).
- **Hits:** there is no stroke limit; the hits of a hole are only capped at 99
  (`piggygolf_add_hits` 0x0598C1). A ball that leaves the screen (left of −0x20, right of 0x15F or
  below 0x10F) is put back (`piggygolf_ball_lost` 0x059F1D, `piggygolf_reset_ball` 0x059F6B;
  where it is put back is *inferred*: the last position). When the ball has stopped the pig is
  placed beside it for the next shot (`piggygolf_place_pig` 0x059E7F).
- **Holes:** **10** ([0x1603] 0–9). After each holed ball the scorecard shows; A goes on to the next
  hole. After the tenth hole (index 9) the final scorecard shows instead, and A leaves the game
  (`piggygolf_draw_phase` 0x05B80C, `piggygolf_scorecard_input` 0x05A507).
- **HUD:** "Level" is the hole number and "Hits" shows the hits of the hole over the per-hole value
  at RAM 0x2170 (`piggygolf_hole_par` 0x05989F), which is also the second scorecard row. That this
  is par is *inferred*; the observed row 1, 2, 3, 4, 6, 7, 9, 10, 11, 12 rises steadily, so it may
  also be something else (for example a running target).

*(code, bank 3, eleventh pass)*

- **Course shapes.** Each hole's course is a list of pieces: convex polygons (0x13-word records
  with a box, an edge count and 0x11-word edges carrying their normals) and circles (0x11-word
  records: centre, box, radius), read from ROM per hole (`piggygolf_load_polygon_edges` 0x0565EB,
  `piggygolf_read_polygon_piece` 0x056D22, `piggygolf_read_circle_piece` 0x056D4E). Positions
  and speeds are 32-bit with 8 fraction bits.
- **Ball physics.** Each frame the ball moves by its speed and is then pushed out of every piece
  it overlaps, up to 10 passes (`piggygolf_move_ball_push_out` 0x056D7A). Its new speed is then
  reflected from the contact normals (polygon faces, corners, circles), and a bounce plays sfx
  0x18 (`piggygolf_ball_bounce` 0x057B8B, `piggygolf_move_ball` 0x059CAA). The exact bounce loss
  and rolling friction were not decoded.
- **Pig behind the course.** While the pig overlaps a course piece it is drawn half-transparent,
  so it shows through the course (`piggygolf_box_hits_course` 0x058A86, `piggygolf_draw_pig`
  0x05AED6).
- **Scorecard.** A 0x20 × 0x0F tile block of text layer 0 (from row 7, column 4) is cleared before
  each scorecard is drawn (`piggygolf_clear_card_area` 0x05B73C; that this blanks the background
  behind the card is *inferred*).

## Controls

| Button | Action |
|--------|--------|
| Left / Right | adjust the angle, 16-tick repeat when held *(code; Denver overview)* |
| A | hold to fill the power, release to swing *(observed)*; on the scorecard: next hole, or leave after hole 10 *(code)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Hole banner → play → holed → scorecard (*observed* for hole 1)
→ next hole; after hole 10 the final scorecard and the menu *(code)*. In code [0x164E] is the
phase: 0 play, 1 after the banner, 2 holed, 3 hole banner, 4 scorecard, 5 final scorecard.

## Graphics

*(observed)* A cheerful sky with swirling wind lines and fluffy clouds, green tiled blocks with
rounded red-and-yellow pipes, a green hill and a red flag; a small pig sprite with a club.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 67–77 sample starts per 300 frames throughout. Most started
waves: 0x1AD710, 0x1ACDB6, 0x1ABD76.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 3)*

| Routine or RAM | Address | Role |
|---|---|---|
| `piggygolf_main` | 0x05BAF5 | per-frame handler |
| `piggygolf_setup_hole` | 0x059B4C | loads hole [0x1603]: map, objects, ball and pig start |
| `piggygolf_pig_input` | 0x05A34D | A hold power 0..26, release swings; Left/Right aim |
| `piggygolf_hit_ball` / `piggygolf_add_hits` | 0x059CE8 / 0x0598C1 | shot; hits per hole capped at 99 |
| `piggygolf_update_ball` / `piggygolf_check_holed` | 0x05A20F / 0x05A037 | ball stopped; holed test |
| `piggygolf_ball_lost` / `piggygolf_reset_ball` | 0x059F1D / 0x059F6B | ball off the screen put back |
| `piggygolf_draw_phase` / `piggygolf_scorecard_input` | 0x05B80C / 0x05A507 | banner, scorecards; A next hole or leave |
| `piggygolf_draw_hud` / `piggygolf_hole_par` | 0x05B128 / 0x05989F | Level and Hits n/m |
| `piggygolf_fade_states` | 0x05BA8F | fades; leave to catalog + 100 |
| `piggygolf_move_ball` / `piggygolf_move_ball_push_out` / `piggygolf_ball_bounce` | 0x059CAA / 0x056D7A / 0x057B8B | ball step, push-out (10 passes), reflection and sfx 0x18 |
| `piggygolf_read_polygon_piece` / `piggygolf_read_circle_piece` | 0x056D22 / 0x056D4E | course pieces from ROM |
| `piggygolf_box_hits_course` | 0x058A86 | pig against the course (drawn half-transparent) |
| `piggygolf_clear_card_area` | 0x05B73C | clears the text-layer block under the scorecard |
| [0x216F] | RAM | course area: buffers, the piece list and far addresses of the hole's shape tables |
| [0x1603] / [0x164E] | RAM | hole 0–9 / phase |
| 0x1644 / 0x2170 | RAM | hits per hole / the per-hole second number |
| 0x160A / 0x1627 | RAM | ball record / pig record (+9 state, +0x0C power, +0x0E aim) |

## Open questions

- What the per-hole number at RAM 0x2170 is (par is *inferred*) and where it is filled in.
- (Answered: power is set by holding A; no stroke limit, only a cap of 99 per hole.)
