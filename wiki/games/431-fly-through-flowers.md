# Fly Through Flowers

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 431 |
| Program ID | 0x52 |
| Flash bank | 5 |
| Menu path | Mini Game → ACTION, entry 30 of 32 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 431` |

A flying game at night: a small propeller creature takes off from a red flower pad and flies
through a row of pink flowers hanging in the sky, picking them off one by one *(observed)*.

Program 0x52 is shared with 12 other games: Fish Killer, [Full Moon Night](432-full-moon-night.md), Funny Face, Happy Smile, Icecream, [Monkey Brothers](436-monkey-brothers.md), Pass Maze Road, Pinball, Polar Bear, Return Capsule, Telescope Pole, Color Stone Loops. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 5)*:

- `main` case 431 at 0x08FC66 calls **`flythroughflowers_main` (0x04D0EC)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x027FAB) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 531 at 0x08FC74 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "Start", with a purple speech bubble over the pad. A row of eleven pink flowers floats across
  the upper middle of the screen; a crescent moon and a dark town skyline are at the bottom.
- HUD panel at the bottom left: a score **00000**, a rainbow-coloured bar, the creature's icon
  with **5** (lives, *inferred*), and a counter with a small "|||" icon starting at **03**.
- Holding Up made the creature climb from the pad; it passed through the flower row, one flower
  vanished with a "+10" pop-up and the score became 00010.
- Each press of A took one from the counter (03 → 02 at frame 204, 02 → 01 at frame 372); what A
  sets off on screen was not seen clearly (a small white spark near the creature).
- The flight back to the pad, the end of a round and the use of the rainbow bar were not seen.

### Rules

*(code, bank 5)*

- **20 rounds** ([0x1601] 1–20), read from the round tables with `far_read`
  (`flythroughflowers_load_round` 0x04E32C). Modes [0x1616]: 0 round start, 1 play, 3 ending,
  4 round select.
- **5 lives** ([0x1607]); this confirms the guess above. The HUD shows the score, the bar
  [0x1604], the lives and the A counter [0x1625] (`flythroughflowers_draw_hud` 0x04D13C).
- **A fires a shot** from the creature and takes one from the counter [0x1625]
  (`flythroughflowers_play` 0x04FB02; the shot is `flythroughflowers_update_shot` 0x04F6F1). So
  the "03" counter is the number of shots; what the shot is for (what it hits) was not followed.
- Touching flowers and other objects gives points (sfx 0x39, 0x3A) (`flythroughflowers_collisions`
  0x04EAF7).
- **The bar fills only once every flower is gone** *(ninth pass; corrects an earlier version of this
  page, which had the flowers filling it)*. `flythroughflowers_flowers_gone` (0x04F642) returns 1
  when no kind-0 object (flower) is left, and play then adds 1 to the bar [0x1604] per game tick up
  to 30 (0x04FC70–0x04FC7F) *(code)*. Observed: the HUD raises the bar from 0 to 20 during the
  round intro (frames 20–128, written at 0x04D212/0x04D2C4); eating a flower at frame 194 (score
  +10) left it at 20; with `flowers_gone` patched to return 1
  (`MYAC_PATCH="5:0x04F642=0x9241,0x9A90"`) the bar climbed from 20 to 30 one step every 2 frames
  (frames 44–64, written at 0x04FC7F) and the round-clear animation followed.
- The round is cleared when the bar is full ([0x1604] > 29) **and** the creature is near the pad
  (`flythroughflowers_play`); the clear animation plays sfx 8, then the next round; after round 20
  the ending (`flythroughflowers_round_clear` 0x04F967). (In the patched run the creature was still
  on the pad, so the round cleared at once.)
- **Objects** (records of 5 words at 0x165B, drawn by `flythroughflowers_draw_objects` 0x04E25F):
  kind 0 the pink flowers (they bob by 1 pixel), 3 islands, 4 a flying saucer, 5 pine cones, 6 a
  hot-air balloon; kinds 8 and 9 appear in rounds 8 and 6 *(code)*. Round 12, reached with the
  round select, showed flowers, islands at the sides, brown pine cones and a winged saucer
  *(observed)*.
- **Islands** (kind 3) chase the creature 2 pixels every 3rd frame while the bar is above 19 and no
  hit or clear is running (`flythroughflowers_update_chaser` 0x04D641) *(code)*. Since the intro
  already leaves the bar at 20, that reading would have them chase from the start, but on round 12
  the side islands stayed put from frame 500 to 699 with the bar at 20 *(observed)*. So the
  condition is not yet understood: the naming pass's reading "they chase only once the flowers are
  gone" is unconfirmed.
- **Pine cones** (kind 5) move 4 pixels a frame in one of four directions and turn back when an
  island is within 24 pixels (`flythroughflowers_update_pine_cone` 0x04DE20) *(code)*.
- **Round 10 has a clock** ([0x162D]), shown and counted down in play.
- A hit shows an explosion (sprite 0x84 frames 0–5, sfx 0x3B) and costs a life; the round starts
  again (mode 0). At 0 lives the game-over count [0x1635] = 90 runs, then message sprite 0xD4 and
  sfx 0x3C, and the game exits (catalog + 100) (`flythroughflowers_creature_hit` 0x04F851).
- **Ending** (mode 3): an animated picture (sprites 0x3C, 0x44, 0x34 cycling); A exits to the
  catalog (`flythroughflowers_ending` 0x04FD4F).
- **Round select that is never shown.** `flythroughflowers_round_select` (0x04CE25, mode 4)
  draws "Level n"; while the lives are full, Up/Down change the round 1–20 (wrapping) and A
  starts play. Only `flythroughflowers_new_game` (0x04D08D) sets mode 4 (0x04D09C), and the
  round start that calls it sets mode 1 right after (0x04CE1D), in the same frame. So the game
  always starts at round 1 *(code; observed: mode [0x1616] goes 0 → 4 → 1 in frame 0)*. With
  `MYAC_POKE="1616=4@3"` the screen appears; two Up presses went Level 1 → 20 → 19 and A started
  round 19, which has a different layout *(observed)*. See
  [Games: unused content](../unused-content-games.md).

No description of this title was found in the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf)
(cdn-reichelt.de) used for the other Mini
Game articles.

## Controls

| Button | Action |
|--------|--------|
| Up | climb *(observed)* |
| Left / Right | fly sideways *(observed: the creature drifted left during Left)* |
| D-pad | moves the creature [0x160F]/[0x1610] (`flythroughflowers_creature_input` 0x04E60D) *(code)* |
| A | fires a shot from the creature and uses one unit of the counter *(observed; code: `flythroughflowers_play` 0x04FB02)* |
| B | no visible effect *(observed)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

Start → play *(observed)* → round clear → next round; after round 20 the ending picture; at 0 lives game over and the exit *(code)*.

## Graphics

*(observed)* A dark blue night sky with faint stars, pink five-petalled flowers, a red flower pad,
a crescent moon, a translucent rounded HUD panel.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 431 -f 2700`)* 82–109 sample starts per 300 frames over
the whole run (84, 83, 87, 103, 109, 95, 92, 82, 88). These are the same counts as
[Crossing](084-crossing.md), with the same start pattern but other wave addresses (most started:
0x1C7680, 0x1C1CDC, 0x1B53BA), so it looks like the same tune stored again *(inferred)*. An
earlier emulator build lost the music when the song looped, at about frame 1800; that is fixed
([docs/spu.md](../../docs/spu.md) §7).

## Unused content

A round-select screen that is never shown (see Rules) *(code, observed with a RAM poke)*. The
dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08) found
nothing else.

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 5)*

| Routine or RAM | Address | Role |
|---|---|---|
| `flythroughflowers_main` | 0x04D0EC | per-frame handler |
| `flythroughflowers_init` | 0x04CC9D | on entry: resources, system_init, start values of 0x1600, 0x1601 and 0x1617 |
| `flythroughflowers_round_select` | 0x04CE25 | mode 4: round select (never shown, see Rules) |
| `flythroughflowers_new_game` | 0x04D08D | resets round, score, lives, A counter, clock, flower flags |
| `flythroughflowers_round_start` | 0x04CDD3 | mode 0: new game if needed, palettes, then mode 1 |
| `flythroughflowers_play` | 0x04FB02 | mode 1: the round |
| `flythroughflowers_load_round` | 0x04E32C | round tables → play variables, TEXT map |
| `flythroughflowers_draw_hud` | 0x04D13C | score, bar, lives, A counter |
| `flythroughflowers_creature_input` | 0x04E60D | D-pad moves the creature |
| `flythroughflowers_update_shot` | 0x04F6F1 | the shot fired with A |
| `flythroughflowers_collisions` | 0x04EAF7 | flowers and objects: points |
| `flythroughflowers_draw_objects` | 0x04E25F | the round's objects (records of 5 words at 0x165B) |
| `flythroughflowers_flowers_gone` | 0x04F642 | 1 when no flower is left; then the bar fills to 30 |
| `flythroughflowers_update_chaser` | 0x04D641 | kind 3 islands move toward the creature |
| `flythroughflowers_update_pine_cone` | 0x04DE20 | kind 5 pine cones, turn back near islands |
| `flythroughflowers_creature_hit` | 0x04F851 | explosion, life lost, game over count |
| `flythroughflowers_round_clear` | 0x04F967 | clear animation, next round or ending |
| `flythroughflowers_ending` | 0x04FD4F | mode 3: ending picture; A exits |
| [0x1601] | RAM | round 1–20 |
| [0x1602] | RAM | score |
| [0x1604] | RAM | the bar: 20 after the intro, 30 once the flowers are gone (full above 29) *(observed)* |
| [0x1607] | RAM | lives (5) |
| [0x1616] | RAM | mode |
| [0x1625] | RAM | A (shot) counter |
| [0x162D] | RAM | round 10's clock |

## Open questions

- What the shot is for and what refills the counter.
- When the islands start chasing (see Rules).
- (Answered: the bar fills once every flower has been taken; the round ends when it is full and the
  creature is back near the pad *(code, observed with a patch)*.)
