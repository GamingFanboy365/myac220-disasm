# Four Boxes (FOUR BOXES)

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 282 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → TABLE, entry 27 of 27 ([docs/game-list.md](../../docs/game-list.md#mini-game--table)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 282` |

A grid puzzle: coloured boxes enter a square grid through gates in the middle of each side and travel to
a grey core in the centre, where they stick; same-coloured boxes are to be linked *(observed; the linking
rule is from the Denver list)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), [Cafeteria](270-cafeteria.md), [IQ Cow](271-iq-cow.md), [Silversphere](272-silversphere.md), [Water Rescue](273-water-rescue.md), [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), [Heroboy](276-heroboy.md), [Bomb Chain Unlimited](277-bomb-chain-unlimited.md), [Block Squad](278-block-squad.md), [Overmaze](279-overmaze.md), [Seven](280-seven.md), [Move Squares](281-move-squares.md), [Airborne Alien](283-airborne-alien.md), [Gliding Apple Girl](284-gliding-apple-girl.md), [Throw the Coins](285-throw-the-coins.md), [Horse Racing](286-horse-racing.md), [Puzzle Ball](287-puzzle-ball.md). Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 282 at 0x0B3C65 calls **`fourboxes_main` (0x09B6C2)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 382 at 0x0B3C73 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- HUD at the left over a colourful pattern: the title "Four boxes", **LEVEL 1**, **SCORE 0**, a cartoon
  plane.
- Blue, magenta, green and white boxes appear in the four gates and slide toward the core one after
  another. Each box stops against the core or against boxes already there, so arms grow from the core in
  all four directions.
- A D-pad press moved a box that was on its way: a green box travelling left moved down one row after
  Down. It then missed the core and travelled on.
- A skull mark appeared next to the core later (meaning not determined). The score stayed 0 in the runs.
- The [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad; boxes come from four directions and same-coloured boxes must be linked
  quickly to pass the level.

## Controls

| Button | Action |
|--------|--------|
| D-pad | shift the box in flight *(observed once for Down)* |
| A, B | no effect seen *(observed)* |
| Back (port C bit 11) | the shared "paused" box with resume / exit; Back at frame 800 opened it and A at 870 resumed play *(observed)* |

## Screens and modes

Play starts at once *(observed)*. Level end and game over were not reached.

## Graphics

*(observed)* Dark grid of round-cornered cells; faceted gem-like boxes; a hatched grey core; a bright diamond-patterned side panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 282 -f 2400`, no input)* Sample starts per 300 frames: 45, 45, 42, 47, 47, 50, 47, 50;
13 distinct waves; most started: 0x1D13D0, 0x1AAF98, 0x1CE252. The starts never stop, so the music keeps going through the run (no drop-out).

## Unused content

None found; not searched.

## Notes for ports

- Logic every second frame (wait argument 2) *(code)*.

## Open questions

- How many same-coloured boxes clear; what the skull means; when the game ends.
