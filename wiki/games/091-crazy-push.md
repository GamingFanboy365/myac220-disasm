# Crazy Push

Markers used below: *(observed)* = seen in `myac220emu` with the user's own dump; *(code)* = read
from the disassembly, with CPU addresses in the bank named; *(inferred)* = a conclusion not
checked directly.

## Overview

| | |
|---|---|
| Catalog number | 91 |
| Program ID | 0x13 |
| Flash bank | 1 |
| Menu path | Mini Game → SPORT, entry 9 of 19 ([docs/game-list.md](../../docs/game-list.md)) |
| Settings screen | none |
| Start the game directly | `myac220emu ROM -c 91` |

A four-player push-out game on an ice floe: the player (1P) and three computer characters
shove each other, pick up items, and try to knock the others into the water *(observed)*.

Program 0x13 is shared with 13 other games: [Crossing](084-crossing.md), [Table Football](085-table-football.md), [Archery](086-archery.md), Color Bead Loops, [Soda Pop](088-soda-pop.md), Shape Switcher, Maze Of Doors, Spin Match, [Climbing Expert](094-climbing-expert.md), [Follow Me](095-follow-me.md), [On Fire](096-on-fire.md), [Jack Adventure](097-jack-adventure.md), Magnet Boy. Games in one program share
its code and library routines *(code: one `main` dispatches all of them)*.

Code entry points *(code, bank 1)*:

- `main` case 91 at 0x0C3CC7 calls **`crazypush_main` (0x027CCF)**, then `menu_draw_battery`, sets
  0x1FEE (commit flags, [docs/memory-map.md](../../docs/memory-map.md)) and calls `wait_frames` (0x0CB886) with argument 2: game logic runs every second frame (30 times a second).
- The twin case 191 at 0x0C3CD5 runs no game; it reads the return catalog from [0x215B] and calls
  `exit_to_catalog` ([docs/menu.md](../../docs/menu.md)).

## Gameplay

*(observed)*

- "ROUND 1". HUD: in each corner a round portrait with a name (**1P** top left, **COM 1** top
  right, **COM 2** bottom left, **COM 3** bottom right) and three hearts; **ROUND 1** and a clock
  **02:50** counting down at the top centre.
- The four characters (the player's in green, the computer ones in blue overalls) slide on a
  snowy ice sheet surrounded by deep blue water.
- Items appear on the ice: a round icon with a hammer, one with a letter, a heart. An item picked
  up is shown next to that character's portrait.
- A character pushed into the water loses a heart (its hearts turn from red to blue) and returns.
  By frame 1900 the player had lost all three hearts and was out of play; the computer characters
  went on.
- The clock runs at about real time (02:50 at frame 100, 02:09 at frame 2600). The end of the
  round was not reached.

the [Denver GMP-270C games overview](https://cdn-reichelt.de/documents/datenblatt/E910/DENVER_GMP-270_GAMES.pdf) (a PDF on cdn-reichelt.de for another handheld that carries the same game titles) gives the D-pad to move and A to use an item, and describes four clowns in a free-for-all
fighting over random items; the last one left wins.

### Rules

*(code, bank 1, sixth pass)*

- **Round set-up** (`crazypush_round_setup` 0x02470E): one of two ice sets by round parity, the four
  characters at the four start corners with 3 hearts each (character 0 is the player), and the
  clock [0x160E] = 0xAA = **170 seconds**, the 02:50 seen in play.
- **Clock.** One second off every 30 calls of `crazypush_clock_tick` (0x026FE9). The game logic runs
  every second frame, so that is one second of real time, as observed. At 0 the "time up"
  message (5) is shown.
- **Pushing.** The D-pad moves the player in 8 directions with a speed ramp up to 8; A pushes
  (`crazypush_player_control` 0x025600). A push knocks back every other active character in reach
  in front of the pusher, along the line between them, 6 or 8 steps depending on the pusher's
  item (`crazypush_push_test` 0x024C5B). A character that ends outside the ice falls into the water
  (`crazypush_char_slide` 0x0254B7).
- **Hearts.** Falling in costs a heart. With hearts left the character comes back at a free start
  corner; at 0 it is out of the round (`crazypush_char_add_hearts` 0x027581). Hearts are drawn red
  while left and in the other frame once lost (`crazypush_draw_hearts` 0x0260C4).
- **Items.** A new item appears every rand(240) + 120 frames at a random spot away from the
  characters, of kind rand(5) + 1 (`crazypush_item_timer_reset` 0x026F3C, `crazypush_item_spawn`
  0x026F68). Kind 5 is a **heart**: +1 heart, at most 3. Kinds 1–4 are held for 240 frames
  (`crazypush_check_item_pickup` 0x0250ED, `crazypush_item_duration` 0x0250BA) and change the push
  (reach and strength). *(Tenth pass, code.)* Push reach: 53 pixels (0x35) with item 1, 30
  (0x1E) with item 3, which also needs no facing, else 22 (0x16) (`crazypush_push_reach`
  0x024B28). Items 1, 3 and 4 knock back 8 steps, the others 6 (`crazypush_push_test` 0x024C5B).
  Item 2 doubles the walking speed (`crazypush_player_control` 0x025600,
  `crazypush_cpu_wander_dir` 0x025AE9).
- **Computer players** choose a target and a plan at random, walk to it and push when close
  (`crazypush_cpu_think` 0x025DEA).
  *(Tenth pass, code.)* Half the time the target is the nearest item, otherwise (or with no item
  on the ice) a random other character (`crazypush_cpu_pick_target` 0x025925); a computer
  character that walks within 9 pixels of the ice edge turns back inward
  (`crazypush_cpu_avoid_edge` 0x025B39).
- **Water animations** *(tenth pass, code)*: seven animations at fixed points of the water, each
  looping a few times and then hiding for a random time (`crazypush_water_anims_init` 0x024578,
  `crazypush_draw_water_anims` 0x026BE1).
- **End of a round.** `crazypush_last_standing` (0x02750D) finds the last character left. The end
  messages (2–6) lead to the next round, a retry or leaving the game, by kind
  (`crazypush_message_update` 0x027269). *(Tenth pass, code.)* When a heart loss leaves one
  character standing, that character wins the round (message 3); **3 round wins end the game**,
  with message 4 if the winner is the player and 6 otherwise (`crazypush_award_round_win`
  0x02748B).

## Controls

| Button | Action |
|--------|--------|
| D-pad | move / push *(observed)* |
| A | push; with an item held the push reaches further or harder *(code, `crazypush_player_control` 0x025600)* |
| Back | the shared "paused" box *(observed)* |

## Screens and modes

ROUND 1 → play *(observed)*. What happens when the player is out (spectate, game over) was only
partly seen: play continued without the player.

## Graphics

*(observed)* A white ice sheet with soft blue shadows inside a dark blue water frame with
sparkles; gold-framed portraits in the corners; small cartoon character sprites with shadows.

## Sound

*(observed with `MYAC_SPU_TRACE=1`, `-c 91 -f 2700`)* 84–109 sample starts per 300 frames over
the whole run (86, 88, 94, 104, 109, 104, 105, 94, 84). An earlier emulator build lost the music
when a song looped, at about frame 2100 here; that is fixed ([docs/spu.md](../../docs/spu.md) §7).
Wave 0x1AD565 started most often (345 times in the earlier run).

## Unused content

None found by the dead-code/table scan ([tools/find_unused.py](../../tools/find_unused.py), 2026-12-08).

## Notes for ports

- Logic every second frame (wait argument 2).

### Code map

*(code, bank 1)*

| Routine or RAM | Address | Role |
|---|---|---|
| `crazypush_main` / `crazypush_init` | 0x027CCF / 0x027C5A | per-frame handler / set-up on entry (music 0x1B) |
| `crazypush_screen_transitions` | 0x027BE2 | screen states 0–3 (fade in, fade out, leave) |
| `crazypush_read_keys` / `crazypush_input_allowed` | 0x024876 / 0x02485D | keys into 0x1610, only in play ([0x1601] = 1) and while [0x1723] is 0; seven game routines use the same test |
| `crazypush_load_palettes` | 0x0248B9 | palette sets by [0x1604] |
| `crazypush_next_sfx_channel` | 0x027BC2 | rotates the sound channel 0–3 |
| [0x1601] | RAM | screen state (1 = play) |
| `crazypush_round_setup` | 0x02470E | ice set, characters, clock 170 s |
| `crazypush_player_control` / `crazypush_cpu_update` | 0x025600 / 0x02605F | player / computer characters |
| `crazypush_push_test` / `crazypush_push_all` | 0x024C5B / 0x024FBF | knock-back of the others |
| `crazypush_push_reach` | 0x024B28 | reach 53 / 30 / 22 px by item |
| `crazypush_cpu_pick_target` / `crazypush_cpu_avoid_edge` | 0x025925 / 0x025B39 | nearest item or a random character / turn back from the edge |
| `crazypush_water_anims_init` / `crazypush_draw_water_anims` | 0x024578 / 0x026BE1 | 7 water animations at fixed points (the draw routine was formerly named `crazypush_draw_items`) |
| `crazypush_award_round_win` | 0x02748B | round win; 3 wins end the game |
| `crazypush_char_slide` / `crazypush_char_add_hearts` | 0x0254B7 / 0x027581 | falling in; hearts, respawn or out |
| `crazypush_item_spawn` / `crazypush_check_item_pickup` / `crazypush_item_effect_tick` | 0x026F68 / 0x0250ED / 0x0278FD | items |
| `crazypush_clock_tick` | 0x026FE9 | one second per 30 calls; time up |
| `crazypush_message_start` / `crazypush_message_update` | 0x0270BD / 0x027269 | round start and end messages |
| `crazypush_draw_portraits` / `crazypush_draw_top_hud` | 0x0261F9 / 0x02673D | corner panels; clock and round |
| [0x1603] / [0x1604] | RAM | round / ice set |
| [0x160E] | RAM | clock in seconds |

## Open questions

- Who wins when the clock runs out? (Answered: 3 round wins end the game; items 1–4 change reach,
  knock-back and speed; kind 5 is a heart *(code)*.)
