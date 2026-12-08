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
- Before each shot an arrow in front of the pig swings through angles; the pig then swings and the
  ball rolls. A spiral swirl marks where the pig is placed for the next shot.
- In the generic run the ball went along the top rail, down to the middle ledge and back, and
  Hits reached 12/1 by frame 2600 without holing out.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to adjust the angle and A to confirm, and says the player only has to
set the strength and angle, with obstacles along the way.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | adjust the angle *(from the Denver overview; the arrow was seen at several angles)* |
| A | confirm / hit *(inferred: a shot followed each A press in the generic run)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Play starts at once *(observed)*. The end of a hole was not reached.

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

*(code, bank 3)* `piggygolf_main` (0x05BAF5) is the per-frame handler. No other routine of this
game has been named yet.

## Open questions

- Is power set by a second press or by holding A? Is there a stroke limit?
