# Japanese Sumo

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 260 |
| Program ID | 0x11 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 14 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 260` |

A one-on-one sumo bout against the computer on a round ring, with a referee between the two
wrestlers, best of three rounds *(observed)*.

Program 0x11 is shared with 10 other games: [Rally](041-rally.md), [GT Racing](042-gt-racing.md), Pair Match, [Jumping Mary](044-jumping-mary.md), Brick Blaster, [Gather Eggs](052-gather-eggs.md), Herculean Guy, [Elvish Boy](250-elvish-boy.md), [Forest Adventure](251-forest-adventure.md), Paper Planes. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 260 at 0x0C3DC2 calls **`japanesesumo_main` (0x09EB02)**, then `menu_draw_battery`, sets
  0x1FED and 0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 1: game logic runs every frame.
- The twin case 360 at 0x0C3DD3 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- **CHOOSE PLAYER**: five portraits with names, **AXELA**, **BALZE** and **MAXN** in the top row,
  **ZEN** and **ZAM** below. A green frame marks the choice; AXELA was chosen with A.
- "STAGE 1", then "GO!". HUD: **1P** with three round markers and a long blue strength bar at the
  top left, **VS** in the middle, the computer's bar and markers with **COM** at the top right.
- The two wrestlers start at the sides of a round patterned ring in a wooden hall with red
  curtains; the referee in a purple robe holds up a fan.
- The wrestlers close in and grapple. In the generic run the player lost all three rounds ("YOU
  LOSE!" at about frames 800, 1900 and 2500, with "ROUND 2" and "ROUND 3" between); after a
  loss the winner raises his arms and the loser is pushed out of the ring. A COM round marker
  turned blue after each COM win.
- What follows three lost rounds was not seen (play was still on the result at frame 2600).

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives Left/Right to move, A to attack and B to wrestle, and says there are opponents of
three difficulty levels with a tip before each bout.

## Controls

| Button | Action |
|--------|--------|
| Left / Right (CHOOSE PLAYER) | move the frame *(code, `japanesesumo_select_input` 0x0B1DB9)* |
| B (CHOOSE PLAYER) | leave to the menu *(code)* |
| A | choose *(observed)*; attack in the bout; in a grip, five presses throw *(code, 0x09E6F9)* |
| Left / Right | move *(from the Denver overview; not isolated)* |
| B | when gripped, five presses shove the COM away *(code, 0x09E6F9)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

CHOOSE PLAYER → STAGE 1 → GO! → round → YOU LOSE! → ROUND 2 … *(observed)*. A won round and stage
2 were not reached in play.

In code *(bank 1)*: a round is lost by the wrestler pushed out of the ring (player X ≤ 0x1D or COM
X > 0x113, `japanesesumo_check_ring_out` 0x09D5F4) or whose strength bar falls to 0
(`japanesesumo_damage` 0x09E13C). A stage is won by **three won rounds** (first to three; the
three HUD markers); three lost rounds end the game. There are **4 stages**: the player's choice
is taken out and the other four wrestlers are put in random order as the opponents
(`japanesesumo_select_input` 0x0B1DB9), and a final victory follows the fourth
(`japanesesumo_next_stage` 0x0B1B82). B on CHOOSE PLAYER leaves to the menu.

*(code, eighth pass)* After **three lost rounds** a defeat picture (frames 0x44–0x4A) plays with a
blinking banner (set 0xFA), then the game leaves to the catalog (`japanesesumo_defeat_show`
0x09EAD1, `japanesesumo_defeat_animate` 0x09D954, `japanesesumo_defeat_banner` 0x09EAAC). The final
victory after stage 4 works the same way with its own picture and banner
(`japanesesumo_victory_show` 0x0B1BAE).

**Moves** *(code, eighth pass)*: when the hit boxes meet, a block pushes the attacker back, a grab
within 0x3B pixels starts a grip, and any other attack hits: the defender loses **3** strength
(`japanesesumo_resolve_hits` 0x09E23F). In a grip, **five A presses** throw the COM (the COM loses
5 strength); when the player is gripped, **five B presses** shove the COM away
(`japanesesumo_player_grip` 0x09E6F9). The COM picks stand, walk or attack at random every 0x28
ticks and blocks when close (`japanesesumo_com_ai` 0x09E8CE); in a grip it throws or shoves, more
likely the longer the grip lasts (`japanesesumo_com_grip` 0x09E7CF).

## Graphics

*(observed)* Detailed painted portraits on the selection screen; large wrestler sprites; a dark
wooden hall with red drapes and a ring with concentric rings of colour.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 260 -f 2700`)* 75–88 sample starts per 300 frames over
the whole run (86, 81, 84, 75, 86, 88, 85, 88, 86; the run ended on the CHOOSE PLAYER screen). An
earlier emulator build lost the music when a song looped, at about frame 1800 here; that is fixed
([docs/spu.md](../../docs/spu.md) §7). Most started waves: 0x1BFBED, 0x1E0A4F, 0x1BDF35.

## Unused content

None found. Whether the five wrestlers differ in strength was not checked.

## Notes for ports

- Logic every frame (wait argument 1); the `main` case sets all three commit flags.

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `japanesesumo_main` / `japanesesumo_init` | 0x09EB02 / 0x09D67D | per-frame handler (table 0xB012) / set-up on entry |
| `japanesesumo_select_show` / `japanesesumo_select_input` | 0x0B1D8A / 0x0B1DB9 | states −2/−1: CHOOSE PLAYER; B leaves |
| `japanesesumo_round_reset` / `japanesesumo_round_show` | 0x09D9B3 / 0x09DAFA | state 0: ring, wrestlers, HUD |
| `japanesesumo_result_update` | 0x0B1FB0 | state 2: banner sub-states (table 0xB01C) |
| `japanesesumo_check_ring_out` | 0x09D5F4 | ring-out decides the round |
| `japanesesumo_damage` / `japanesesumo_knockdown_wait` | 0x09E13C / 0x09E9C0 | strength 0 decides the round |
| `japanesesumo_win_banner` / `japanesesumo_lose_banner` | 0x0B1BDF / 0x0B1C4D | next round, next stage or defeat |
| `japanesesumo_next_stage` | 0x0B1B82 | next opponent; final victory after stage 4 |
| `japanesesumo_draw_round_marks` | 0x0B16FA | round markers |
| [0x1600] / [0x1601] | RAM | main state −2…7 / banner sub-state 0–9 |
| 0x162A / 0x164F | RAM | player / COM wrestler records (+0x22 strength) |
| [0x160A] / [0x160B] | RAM | rounds won by player / COM |
| [0x1614] / 0x161B | RAM | stage / opponent order |
| `japanesesumo_resolve_hits` | 0x09E23F | block, grab, or hit (−3 strength) |
| `japanesesumo_player_grip` / `japanesesumo_com_grip` | 0x09E6F9 / 0x09E7CF | five A throw / five B shove; the COM's side |
| `japanesesumo_com_ai` | 0x09E8CE | COM choice every 0x28 ticks |
| `japanesesumo_defeat_show` / `_defeat_animate` / `_defeat_banner` | 0x09EAD1 / 0x09D954 / 0x09EAAC | defeat picture and banner → catalog |
| `japanesesumo_victory_show` | 0x0B1BAE | final victory picture |

## Open questions

- Whether the five wrestlers differ in strength. (Answered: after three lost rounds a defeat
  picture and banner show, then the game leaves to the catalog *(code)*.)
