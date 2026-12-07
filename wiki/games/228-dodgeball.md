# Dodgeball

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 228 |
| Program ID | 0x41 |
| Flash bank | 4 |
| Menu path | Mini Game → SPORT, entry 11 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 228` |

A dodgeball match on a sandy court: the player's team of two kids in white at the near end
throws balls at two blue saucer-shaped creatures at the far end *(observed)*.

Program 0x41 is shared with 16 other games: Cake Party, Cartoon Puzzle, [Good Fisherman](218-good-fisherman.md), Jumping Eggs, [Motocross](220-motocross.md), [Open Gold Box](221-open-gold-box.md), [Seize Jewelry](222-seize-jewelry.md), Super Brick, X Training, Super Porter, [Gas Station](226-gas-station.md), Super Pizza, [Greedy Girl](229-greedy-girl.md), Panda Labyrinth, [Beach Volleyball](231-beach-volleyball.md), [Cake Store](232-cake-store.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 4)*:

- `main` case 228 at 0x08E465 calls **`dodgeball_main` (0x043768)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x03FFB8) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 328 at 0x08E473 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "ROUND 01". HUD at the top: the player's portrait with a red bar at the left, a counter
  **120** in the middle that counts down, and a blue creature icon with a blue bar at the right.
  Under each portrait are three stars.
- The court is a sandy rectangle with white lines inside a wooden fence, seen from behind the
  player's team. Orange balls lie along the centre line and get thrown back and forth.
- In 2 700 frames of the generic run the red bar got shorter (the player's team was hit) and the
  blue bar stayed full.
- The counter runs at about real time (120 at frame 100, 110 at 800, 098 at 1500, 080 at 2600).
  The end of the round was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move, A to throw the ball and B to switch player.

## Controls

| Button | Action |
|--------|--------|
| D-pad | move the active player *(observed)* |
| A | throw *(from the Denver overview; balls were thrown during A presses but not isolated)* |
| B | switch to the other player *(from the Denver overview; the white ring that marks the active kid was seen on both kids)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

ROUND 01 → play *(observed)*.

## Graphics

*(observed)* A dusty court with a wooden fence, pine trees and a pale sky behind; cartoon kids
with large heads, round blue creatures with arms and a shadow; a white selection ring under the
active kid.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 228 -f 2700`)* 81–92 sample starts per 300 frames over
the whole run (87, 86, 92, 83, 88, 91, 81, 88, 84). An earlier emulator build lost the music when
a song looped, at about frame 2100 here; that is fixed ([docs/spu.md](../../docs/spu.md) §7). Most
started waves: 0x16ACE9, 0x18782D, 0x16AE51.

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2).

## Open questions

- Do the bars show team health or the number of hits left? What are the stars (rounds won)?
- What happens when the counter reaches 0?
