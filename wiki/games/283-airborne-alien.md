# Airborne Alien

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 283 |
| Program ID | 0x31 |
| Flash bank | 3 |
| Menu path | Mini Game → ACTION, entry 22 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 283` |

A falling game: a red flying saucer drops a small creature at the top of a tall shaft of night
sky, and the player steers it down past blocks while collecting pick-ups *(observed)*.

Program 0x31 is shared with 18 other games: [Hell Marksman](269-hell-marksman.md), Cafeteria, Iq Cow, Silversphere, Water Rescue, [Anti Gravity Robo](274-anti-gravity-robo.md), [Piggy Golf](275-piggy-golf.md), Heroboy, Bomb Chain Unlimited, Block Squad, Overmaze, Seven, Move Squares, Four Boxes, [Gliding Apple Girl](284-gliding-apple-girl.md), Throw The Coins, [Horse Racing](286-horse-racing.md), Puzzle Ball. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 3)*:

- `main` case 283 at 0x0B3C7B calls **`airbornealien_main` (0x08FCEC)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0AFF98) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 383 at 0x0B3C89 runs no game; it reads the return catalog from [0x2161] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "LEVEL 1". HUD: a **Level-1** badge, a long two-colour bar, and **SCORE 00000** across the top.
- The saucer appears at the top (about frame 300) and the creature falls. The view scrolls
  downwards past pink hearts, small blue tiles with stars and groups of orange brick blocks.
  Yellow stars burst out when something is collected.
- The score went 0 → 30 → 70 → 90 by frame 1000 and 110 by frame 2400.
- At about frame 1000 the bottom of the shaft came into view: blue blocks, green bulb plants and
  a small animal. At frame 1800 "FAILED!" was shown; after a fade the saucer returned (frame
  2100) and the drop started again with the score kept.
- Why the attempt failed was not determined (time on the bar running out, or landing in the
  wrong place).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to steer the falling object, which must collect useful things, avoid the
obstacles and reach a castle at the bottom to pass the level. No castle was seen in the emulator.

*(code, bank 3, tenth pass)*

- **The long bar** [0x1616] runs down every frame of the fall; at −0x92 the attempt fails
  (FAILED!, sfx 0x1B) (`airbornealien_play_phase` 0x08F455). After level 5 the game ends (state
  0x25B): **five levels**.
- **Objects** by kind (`airbornealien_update_objects` 0x08F905): kind 10 is collected (sfx 0x22,
  SCORE up, a star burst); kinds 0 and 26 refill the bar (sfx 0x25); kinds 49, 51, 62 and 64 hurt
  (bar down); kind 12 is the goal (level clear). Touching a block of kind 0x3E8 fails at once
  (`airbornealien_player_vs_blocks` 0x08F04D). Which pictures these are was not checked.
- Left / Right steer at 2 pixels a frame (`airbornealien_player_input` 0x08F340), as the Denver
  overview says; another key starts a short rise that scrolls the view back up (sfx 0x23); which
  button was not checked.

## Controls

| Button | Action |
|--------|--------|
| Left / Right | steer while falling *(from the Denver overview; drift was seen but not tied to a button)* |
| A, B | not determined |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

LEVEL 1 → saucer drop → fall → FAILED! → retry *(observed)*.

## Graphics

*(observed)* A dark blue starry background with pink hearts, framed by icy blue edges; orange
bricks in small pyramid and square groups; small cartoon sprites.

## Sound

*(observed with `MYAC_SPU_TRACE=1`)* 104–126 sample starts per 300 frames throughout. Most started
waves: 0x1B353A, 0x1D13D0, 0x1CBE1A.

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 3; Gold Miner template)*

| Routine or RAM | Address | Role |
|---|---|---|
| `airbornealien_main` / `airbornealien_init` | 0x08FCEC / 0x08E631 | per-frame handler / set-up on entry (music 0x0C) |
| `airbornealien_setup_level` | 0x08E825 | state 600: level + 1, palettes and data |
| `airbornealien_load_background` | 0x08E7A4 | state 608: background map |
| `airbornealien_state_level_banner` | 0x08E565 | state 605: "level n" |
| `airbornealien_state_play` / `airbornealien_draw_scene` | 0x08FCDA / 0x08ECAE | state 601: updates, drawing |
| `airbornealien_state_message` | 0x08E5B7 | states 602/603/607: banner (e.g. FAILED!), then 600, 608 or exit |
| `airbornealien_handle_fade_request` | 0x08E508 | fade request in [0x1601] |
| [0x1604] / [0x1605] | RAM | state 600–608 / level |
| `airbornealien_play_phase` / `airbornealien_player_input` | 0x08F455 / 0x08F340 | the falling bar, FAILED!, five levels / steering and the rise |
| `airbornealien_update_objects` / `airbornealien_player_vs_blocks` | 0x08F905 / 0x08F04D | object kinds: score, refill, hurt, goal / blocks that fail at once |

## Open questions

- Is the score from hearts, stars or both? Kind 10 objects score *(code)*; which picture that is
  was not checked. (Answered: the long bar runs down during the fall and the attempt fails when it
  reaches −0x92 *(code)*.)
