# Games: unused content

Content in the game code of all eight flash banks that the shipped code never reaches, found by
a systematic scan (December 2026) and then checked by hand and in `myac220emu`. The menu's own
unused content (hidden games, test mode, name strings) is on
[the menu's page](menu/unused-content.md). Markers: *(observed)* = seen in `myac220emu` with the
user's own dump; *(code)* = read from the disassembly; *(inferred)* = a conclusion not checked
directly. Addresses are 22-bit CPU addresses in the bank named.

## How the scan works

[`tools/find_unused.py`](../tools/find_unused.py) (Python standard library; run it with your own
dump, it writes nothing into the repository) disassembles each bank twice with `myac220dasm`
and reports four kinds of candidates:

- **Dead code.** The disassembler only follows code that something reaches, so the gaps in its
  listing are searched for the compiler's function prologue (`PUSH BP TO [SP]`, `SP -= n`,
  `BP = SP + 1`). Those addresses are disassembled too, then a reachability pass runs from the
  reset and interrupt vectors through calls, jumps, fall-through and switch tables. Anything
  whose address also appears as a far pointer in the bank counts as reached. A routine nothing
  reaches is listed with its size, its callees and the game whose code surrounds it. Routines
  with the same code shape in three or more places are grouped as one **family**.
- **Switch states never entered.** For each `switch` on a plain RAM variable, every constant
  stored into that variable is collected; cases no store selects are listed. Stores that are
  not constants (increments, computed values) make the result weak, and those are listed
  separately.
- **Key combinations.** Two `input_get_key` tests (held or newly pressed) where the second is
  only reached if the first passed, e.g. "A held and B held".
- **Sound numbers.** The constant song and effect numbers each game plays. The sound libraries'
  sizes are not decoded yet, so this does not find unused sounds.

The result is a candidate list, not a list of finds: function pointers kept in RAM tables,
writes through pointers and states entered by `state++` all give false candidates (an example
is below). One run over the eight banks takes about four minutes.

| Bank | Prologues in gaps | Dead routines | Dead words | Of them in families | Switches | Unset cases (constant stores only) | Key combinations |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 240 | 247 | 27 468 | 135 routines | 240 | 3 | 5 |
| 1 | 304 | 312 | 43 724 | 236 | 308 | 7 | 4 |
| 2 | 260 | 275 | 29 490 | 235 | 210 | 15 | 1 |
| 3 | 253 | 266 | 24 734 | 205 | 252 | 2 | 0 |
| 4 | 213 | 218 | 20 507 | 167 | 249 | 3 | 0 |
| 5 | 221 | 222 | 32 255 | 170 | 237 | 2 | 1 |
| 6 | 100 | 107 | 6 263 | 102 | 54 | 0 | 0 |
| 7 | 181 | 150 | 11 750 | 129 | 52 | 0 | 0 |

In all, 1 797 routines (196 191 words) are reached by nothing. 1 379 of them (119 667 words)
belong to families: library and template code that every program carries (below). The other
418 routines (76 524 words) have at most one other copy; 132 of them (14 107 words) carry a game's name prefix or sit between routines of one game.

## Showing code that nothing calls

Two debug variables of `myac220emu` (see the top of `src/main_emu.c`) make dead code visible
without touching the dump file:

- `MYAC_PATCH=BANK:ADDR=W1,W2` replaces words of the loaded flash image in memory. A far call is
  `F04s LLLL` (s = the target's segment, 6 bits; LLLL = its low 16 bits), so pointing an existing
  `CALL` at a dead screen handler makes the game run it.
- `MYAC_POKE=ADDR=VAL@F0-F1` writes a RAM word before each of those frames, to force a state.

## Confirmed finds

### Three screens in the menu bank that no case calls (bank 0)

Bank 0 holds the menu and the bank's own games. Its `main` dispatches every screen number through
one switch; these three handlers have the usual screen shape (`screen_entered`, set-up, a state
switch on [0x1600], exit) but no case of that switch, and no pointer, leads to them *(code)*. All
three were shown by pointing the Tennis case's call at 0x0A161C at them and starting catalog 10:

| Handler | What it shows *(observed)* | Command |
|---|---|---|
| 0x0A1946 `basketball_settings_main` | A "BASKETBALL SETTINGS" page in the style of the other sports' settings screens: "PLAYER SELECT" with a 1 Player and a 2 Players figure; Right moves the selection. See [Basketball](games/028-basketball.md) | `MYAC_PATCH="0:0A161C=F04A,1946;0:0A1955=9F0F,1963" myac220emu ROM -c 10` |
| 0x0A3BDF `controller_grip_note_main` | A white page with a picture of a hand holding a slim white motion remote with a wrist strap, under a one-line note starting "Note: Hold the controller". It returned to the main menu within 200 frames without input | `MYAC_PATCH="0:0A161C=F04A,3BDF" myac220emu ROM -c 10` |
| 0x0A6A1F `swing_warning_main` | A black page with a yellow warning triangle and a few lines asking the player not to hit people or objects while swinging the remote controller, and to grip it firmly. Without input the emulator then showed a "FAMILY SPORT 220 in 1" title with "PRESS A BUTTON" | `MYAC_PATCH="0:0A161C=F04A,6A1F" myac220emu ROM -c 10` |

The Basketball handler would show nothing even if a case called it: on its first frame it runs its
set-up (0x0A1996), stops the music and at once exits to "this catalog number − 100"
(0x0A1953–0x0A195F) *(code)*. The second `MYAC_PATCH` word pair above turns that exit into a jump
to the state switch, and only then does the page appear. That matches what Basketball's settings
slot 128 does today: it goes straight on to the game. The eighth naming pass named the page's
routines (0x0A1A0F–0x0A1E46): its input code handles pages and rows like the other settings
screens, but page 0 holds only the player choice and moving past it starts the game; with the
page shown, A set its state to 0x0B (start) at once *(observed)*. So no further options are
hidden behind it.

The unit has only buttons, yet the menu bank holds a motion-remote grip picture and a swing
warning that leads to a "FAMILY SPORT 220 in 1" title, the name this collection already carries.
Outside sources explain this. "Family Sport" is a multi-game software series by Shenzhen Senca
Technology, which first appeared around 2008 on Wii-style TV consoles with motion remotes and later
spread to handhelds; revisions with 41 to 220 games are known, built first for Sunplus SPG2xx and
later for GeneralPlus GPL162xx chips. A handheld wiki names this unit's set as Senca's Family
Sport 220-in-1. So the grip picture and swing warning are most likely left over from the TV
(motion-remote) builds of the same software *(inferred from those sources; nothing in the ROM names
Senca)*. Many of this ROM's game titles (Crazy Push, Cups Changing, Pirate Landing, Shudu, Find
Fault, Monkeys, Gold Miner, Diamond Forest, FreeCell...) appear in a fan wiki's list of
Family Sport games that the developer MOMA later re-made for newer consoles, which fits.

Sources (fan-run wikis, so unverified; checked 2026-12-15):
[Family Sport series](https://bootleggames.fandom.com/wiki/Family_Sport_series),
[Shenzhen Senca Technology](https://bootleggames.fandom.com/wiki/Shenzhen_Senca_Technology_Co.,_Ltd),
[MOMA](https://bootleggames.fandom.com/wiki/MOMA),
[Handhelds Wiki: My Arcade Go Gamer Portable (Family Sport 220-in-1)](https://handhelds.wiki/My_Arcade_Go_Gamer_Portable_(Family_Sport_220-in-1)).

### Glide Object: an unused in-game main menu (bank 3)

`glideobject_main` (0x08CAF0) switches on [0x1601] through the table at 0xC4A7 (ten cases). The
game starts at the level select. No code stores 7, 8 or 9, and those cases are stubs:
case 7 (0x08E4B4) is an empty function, case 8 (0x08E4BD) only clears the sprites, case 9
(0x08E4C9) reads the D-pad and calls 0x080B7E *(code)*. Right after case 6's routine sits
0x08E38C (`glideobject_unused_menu_setup`), which nothing calls. It blacks the palette, loads
palettes, draws TEXT maps 5 and 6 and places sprites *(code)*. Run once, it shows a blue screen
titled "MAIN MENU" with three buttons, "PLAY", "HOW TO PLAY" and "QUIT" *(observed)*:

    MYAC_PATCH="3:08CB2C=F048,E38C" MYAC_POKE="1601=8@400-403;1601=7@404-700" myac220emu ROM -c 291 -f 700 -o DIR

(The game logic does not run every frame, so state 8 is held for four frames. State 7 then keeps
the picture still. If the routine runs every frame it blacks the palette each time and the screen
stays black.) The menu's input handling was not found; case 9 may be what is left of it
*(inferred)*. See [Glide Object](games/291-glide-object.md).

### Balance Ball: A+B ignores holes (bank 5)

`balanceball_tile_check` (0x03C45B) tells the ball routine what the ball is over. It returns 1
for a hole (the caller starts the fall, state 2), 2 for the goal (state 101), 3, or −1 for
nothing. Its first lines return −1 at once while A and B (keys 6 and 7) are both held, so holes
and the goal stop working *(code)*. With A+B held from frame 300, `MYAC_BREAK_PC=03C474` stops at
frame 304, so the branch runs *(observed)*. A scripted run that rolled the ball onto the
bottom-left hole set off neither a fall nor a goal, *with or without* A+B. The visible effect was
therefore not shown, and the hole/goal rule needs more study. Nothing on screen mentions the
combination: probably a developer shortcut *(inferred)*. See [Balance Ball](games/421-balance-ball.md).

### Return Capsule, Telescope Pole and Fly Through Flowers: level-select screens that nothing opens (bank 5)

Three program-0x52 games carry a level-select screen that normal play never shows. In each, the
game starts straight at level 1 *(observed)*, and the only stores to the mode variable never
leave it on the select value at the start of a frame *(code)*:

| Game | Select routine | Why it is never shown | Poke that shows it |
|---|---|---|---|
| [Return Capsule](games/440-return-capsule.md) | `returncapsule_level_select` 0x088A1F (mode [0x1603] = 1; Up/Down level 1–18, A plays) | only `returncapsule_init` (0x0889ED) and the select screen (0x088A96) write [0x1603], both with 0 | `MYAC_POKE="1603=1@3"`: two Up presses chose LEVEL 03, A started it |
| [Telescope Pole](games/441-telescope-pole.md) | `telescopepole_level_select` 0x06EF1C (mode [0x1603] = 1; Up/Down level 1–15, A plays) | only `telescopepole_init` (0x06EECE) and the select screen (0x06EFD2) write [0x1603], both with 0 | `MYAC_POKE="1603=1@3"`: two Up presses went 01 → 15 → 14, A started level 14 |
| [Fly Through Flowers](games/431-fly-through-flowers.md) | `flythroughflowers_round_select` 0x04CE25 (mode [0x1616] = 4, "Level n"; Up/Down round 1–20 while the lives are full, A plays) | `flythroughflowers_new_game` sets mode 4 (0x04D09C), but the round start that calls it sets mode 1 (0x04CE1D) in the same frame; a RAM watch shows 0 → 4 → 1 in frame 0 | `MYAC_POKE="1616=4@3"`: two Up presses went Level 1 → 20 → 19, A started round 19 |

All three are reached with the poke and work as written *(observed)*. They look like a level
select left switched off for the release *(inferred)*.

### Chess: an undo key that reads the wrong word (bank 2)

`chess_undo_key` (0x083E5C) runs every frame from `chess_main` (call at 0x08654A). On the player's
turn, with moves in the history, it takes back the last two moves (`chess_history_undo` twice,
sfx 2) when `input_get_key(0x42)` returns 3. 0x42 is the virtual-key code of B, but
`input_get_key` indexes the key-state array (base 0x2022 in bank 2), so it reads RAM 0x2064, a
palette shadow word *(code)*. That word was written only during the fade-in and then stayed
0x4105 in a 1 500-frame run, and B did nothing *(observed with `MYAC_WATCH=2064`)*. The undo is
reached by the code but cannot trigger: an undo on B wired to the wrong key call *(inferred)*.
Found in the fifth naming pass, not by the scan. See [Chess](games/233-chess.md).

### Polar Slot Machine: an unreachable bet case and a ×5 bet (bank 1)

In `polarslotmachine_bet_state` (0x0BDA2B) the switch on the pressed button [0x1619] (table
0xC331) has a case 0 that calls `polarslotmachine_unused_timer_check` (0x0BE31C, a credits-based
timer check that nothing else calls), but the routine returns before the switch unless
[0x1619] > 0, so case 0 never runs *(code)*. `polarslotmachine_spin_start` (0x0BDABA) debits five
times the bet when [0x161C] is set; no slot routine writes [0x161C], and it
stayed 0 through a run with a spin *(code, observed with `MYAC_WATCH=161C`)*. Found in the fifth
naming pass. See [Polar Slot Machine](games/081-polar-slot-machine.md).

### Black Jack: an unused congratulations ending (bank 0)

`blackjack_update` switches on the state [0x1601] with six cases, 0–5. State 4 is GAME OVER (the
bank is under $1). State 5, `blackjack_state_5` (0x0680D9), is a copy of it that draws sprite
0x7E frame 1 instead of frame 0, then fades out and exits the same way. The only stores to
[0x1601] in the Black Jack code write 0, 1, 2, 3 and 4 (0x0A4B6C, 0x067B1C, 0x067C83, 0x067F80,
0x067F78, 0x06803C), so nothing enters state 5 *(code)*. In a 5 000-frame run with A and B
pressed every 60 frames the state took only the values 0–3 *(observed with `MYAC_WATCH=1601`)*.
Forced with

    MYAC_POKE="1600=0@300;1601=5@300" myac220emu ROM -c 39 -f 500 -o DIR

it shows **"CONGRATULATIONS! YOU'VE FINISHED THE GAME!"** over the table, then fades out
*(observed; [0x1600] is the state's frame counter and must be reset, or the state ends at once)*.
The game has no win condition that leads to it: probably an ending dropped from the design
*(inferred)*. Found in the sixth naming pass. See [Black Jack](games/039-black-jack.md).

### Table Tennis: a celebration effect that jumps over itself (bank 0)

In the game-start, game-won and match-result states (0x64, 0x65, 0x1B), Table Tennis spawns up to
three effects on a timer (`tabletennis_effects_spawn_timer` 0x08DF4A, `tabletennis_effects_spawn`
0x08DD12: a random timer, limit, x and kind per slot) and calls `tabletennis_effects_update`
(0x08DE87) every frame. That routine's first instruction after the prologue is `PC = 0xDF47`
(at 0x08DE8E), which jumps over its whole body, 0x08DE90–0x08DF46. The body would step the three
slots, clear sprite 0x36 + n when one ends and load palette 0x23 or 0x37/0x4C through two helpers,
0x08DE3C and 0x08DE59, which nothing else calls *(code)*. In a 3 000-frame run the updater was
entered from frame 20 and the spawners ran at frames 20 and 42, but a break on 0x08DE90 never
stopped *(observed with `MYAC_BREAK_PC`)*. With the jump replaced by two NOPs
(`MYAC_PATCH="0:8DE8E=F165,F165" myac220emu ROM -c 22`) the body runs and the helpers are called
(frames 64 and 70), but frames 0–260 are pixel for pixel the same as without the patch
*(observed)*. So the spawned effects never show, and what they were meant to look like is not
known. See [Table Tennis](games/022-table-tennis.md).

### Color Bead Loops: an unused Up/Down aiming mode (bank 1)

`colorbeadloops_aim_update` (0x0B3375) has two ways to aim. With [0x1625] = 0, Left and Right
turn the fish. With [0x1625] = 1, all four directions are read, and each turns the aim [0x1603]
only within its own quadrant of the 72 directions *(code)*. The only store to [0x1625] in the
game writes 0 at set-up (0x0B2428), so the second mode never runs; Up or Down held in play leave
the aim unchanged *(observed)*. Forced with

    MYAC_POKE="1625=1@350-900" myac220emu ROM -c 87 -i C:0x20:400:500

Up moved the aim from 1 to 0x13, Down from 1 to 0x48 and on to 0x37, Left from 1 to 0x25, and
the fish turned on screen *(observed)*. Found while checking the sixth naming pass. See
[Color Bead Loops](games/087-color-bead-loops.md).

### Ice Hockey: graded shot power that is never used (bank 3)

`icehockey_tap_power` (0x0600D9, called from the swing at 0x06154D) copies the three tap counters
of key index 0x0A and their sum, then sets `R1 = 6` at 0x060115 and jumps to the exit at 0x060116.
The if-chain after the jump, 0x060118–0x0601AF, would grade the counters into a power of 0–9, but
nothing jumps into it, so every shot has power 6 *(code)*. In a run with A held for 30 frames at a
time, the power word (RAM 0x1637) was written with 6 on every shot *(observed with
`MYAC_WATCH=1637`)*. A code-only finding: nothing on screen shows it. Probably a tap-for-power
feature that was switched off *(inferred)*. Found in the seventh naming pass. See
[Ice Hockey](games/029-ice-hockey.md).

### Golf: 730 words after an early exit (bank 0)

`golf_clamp_power` (0x05F57E) sets the swing power [0x171E] to at most 0x47, then jumps to its own
epilogue (`PC = 0xF86C` at 0x05F590). The body after the jump, 0x05F592–0x05F86B (730 words), is
never run: nothing jumps into it *(code)*. It reads the key-0x0A counters 0x172E/0x172F that
`golf_swing_input` fills and ends by setting the power to `rand` + 0x18, so it looks like an
older way of turning the swing input into power *(inferred)*. In a 3 000-frame run with A held for
40 frames every 200 frames (`-c 12`), a break on 0x05F57E stopped at frame 542 and a break on
0x05F592 never stopped *(observed with `MYAC_BREAK_PC`)*. A code-only finding: nothing on screen
shows it. Found in the seventh naming pass. See [Golf](games/012-golf.md).

### Block Construction: nine walls before the starting level (bank 2)

`blockconstruction_main` (0x042BEE) calls `blockconstruction_reset` (0x0451E0) with level 1 (call
at 0x042C01) and straight away again with level 10 (0x042C0A). The level only goes up from there
and the game ends after level 17 (`blockconstruction_banners` 0x0440E0), so the walls of levels
1–9 are never played *(code)*. With the level word watched, [0x1673] was written 1 and then 0x0A
in the first frame *(observed with `MYAC_WATCH=1673`)*. With the second call patched to level 1
(`MYAC_PATCH="2:042C08=9241"`), the game opened at "Lv 01" with a wall of a different shape from
level 10's *(observed)*. Perhaps a test start level left in *(inferred)*. Found in the eighth
naming pass. See [Block Construction](games/240-block-construction.md).

### Bombman: a bigger-blast item that never appears (bank 2)

`bombman_item_pickup` (0x04835A) handles four item kinds: 0xB stops the other side, 0xC a
shield, 0xD a **bigger blast** (flags [0x1631]/[0x1632]) and 0xE extra speed, and
`bombman_bomb_explode` (0x04882C) widens the blast from one cell to two for an owner with the 0xD
flag. But `bombman_spawn_item` (0x048117) picks the kind from a random 0–99 as 0xB (up to 0x20),
0xC (up to 0x41) or 0xE (0x0482B5–0x0482CF), and nothing else writes a kind to [0x162C] (the round reset
only clears it to −1), so kind 0xD is never placed *(code)*. In a 6 000-frame run six items were spawned, all 0xB, 0xC or 0xE *(observed with `MYAC_WATCH=162C`, `-c 266`, Left held)*. A code-only finding: the item
is never on screen. Found in the eighth naming pass. See [Bombman](games/266-bombman.md).

### Chess: a defence step that walks the wrong list (bank 2)

When several of the computer's pieces are threatened, `chess_ai_try_defend` (0x023937) first
copies the threats whose square no computer piece guards from the list at 0x1776 to 0x181E
(`chess_list_undefended_threats` 0x027375, count [0x187E]). The next step,
`chess_defend_multi_take_safely` (0x0275F1), walks 0x181E (`R4 = 0x181E` at 0x027621), but the one
after it, `chess_defend_multi_flee` (0x02787B), walks 0x1776 (`R4 = 0x1776` at 0x02789A) for the
same count, as does `chess_defend_multi_take_any` (0x027B18). So the flee step can move a piece
that is already guarded and skip an unguarded one *(code)*. Probably an oversight in the game
rather than a dropped feature *(inferred)*. A code-only finding: it changes which move the
computer picks, which was not tried in the emulator. Found in the eighth naming pass. See
[Chess](games/233-chess.md).

### Fruit Family: a level skip on a key counter that is never set (bank 2)

`fruitfamily_play_frame` (0x0857AB) starts by testing the sixth held-key counter [0x1671]. When it
is set, the routine adds one to the level (back to 1 after level 10), sets state 0 and fades out:
a level skip. The play input routine (`fruitfamily_play_input` 0x0856C4) only ever writes 0 to
[0x1671], so the branch cannot run *(code)*. Pressing B, A, Up, Right, A+B and both volume keys in
turn (`-c 241`, frames 300–660) gave only three writes to [0x1671], all 0 *(observed with
`MYAC_WATCH=1671`)*. A code-only finding: nothing on screen shows it. Probably a debug key that
was disconnected *(inferred)*. Found in the seventh naming pass. See
[Fruit Family](games/241-fruit-family.md).

### Basketball: a power meter that draws nothing (bank 0)

`basketball_power_meter_update` (0x08A949) is still called each game tick. After a release it
steps a meter value [0x16AC] by 3 up to the strength [0x16B0] × 5, holds it for 0x0A frames,
clears sprites 0x64–0x6F and works out a position beside the hands, but it never draws a sprite
*(code)*. A break on 0x08A949 stopped at frame 272 of `-c 28`; with its first word patched to
RETF (`MYAC_PATCH="0:08A949=9A90"`, throws at frames 500 and 600) all 351 frames written from 0
to 700 were identical to an unpatched run *(observed)*. Since the shot strength is also a
constant 9, this looks like the remains of a hold-for-power shot that was switched off
*(inferred)*. A code-only finding: nothing on screen shows it. Found in the tenth naming pass.
See [Basketball](games/028-basketball.md). (Basketball's left-out settings screen is listed
above, under the menu bank's screens.)

### Tennis: a key-0x0A log nobody reads (bank 0)

`tennis_main` calls `tennis_log_key0a_states` (0x05ABDA) every frame. When input key index 0x0A
is first non-zero it stores that key's state for three frames in 0x17E3–0x17E5 (index [0x17E6])
and then clears all three; no other code reads those words *(code)*. In a 3 000-frame `-c 10`
run with A every 40 frames, the only reads of 0x17E3–0x17E6 were of the index, by the routine
itself (0x05ABE7, 0x05AC22) *(observed with `MYAC_RWATCH=17E3-17E6`)*. Key 0x0A is the
unidentified key that Golf's swing input (`golf_swing_input` 0x05DAC1) and Darts
(`darts_count_key0a_states` 0x072E30) also count; no known button sets it. A code-only finding:
nothing on screen shows it. Found in the tenth naming pass. See [Tennis](games/010-tennis.md).

### Racing: three stats and a grade nobody reads (bank 4)

`racing_stat_add` (0x05ABF1) adds a delta to one of three words at 0x1770–0x1772 and keeps it
within 0–9; the player set-up (`racing_player_state_clear`, at 0x0894BE) starts all three at 5,
and untraced code at 0x08746A adds 1 to a random one below 9. Nothing else reads them *(code)*.
`racing_player_grade` (0x0874EF) is called each frame by `racing_update_player`; it stores 4 in
[0x1777] and jumps to its own epilogue (0x0874F9), skipping code (0x0874FB–0x087524) that would
grade [0x176D] (0–100) into 0–3; nothing reads [0x1777] either *(code)*. In a 3 000-frame `-c 25`
run with A held from frame 450, the only reads of 0x1770–0x1772 were at frame 1, by
`racing_stat_add` itself (0x05AC05), and there were no reads of 0x1777 *(observed with
`MYAC_RWATCH`)*. The other bank-4 uses of the number 0x1770 (0x08658D, 0x086699) are the constant
6 000 in the results' time arithmetic, not this address *(code)*. Perhaps kart stats and a driving
grade that were dropped; what they measured is unknown *(inferred)*. A code-only finding: nothing
on screen shows it. Found in the eleventh naming pass. See [Racing](games/025-racing.md).

### Re-found known items

The scan found these again without being told about them, which suggests it works: Monkeys' A+B
level skip (`monkeys_read_input` 0x05F34B, bank 2, keys 6+7) and Happy Night's banner states
2, 4 and 6 (`happynight_banner_update` 0x0AFF60, bank 1, listed among the weak switch results
because the banner state is also incremented).

## Families: template and library code left in every program

Each family is reported once here. A game article only says how many of its unreached routines
are family members. Sizes are in words, and "copies" counts the unreached copies in all banks
*(code)*:

| Family | Copies × size | Example | What it is |
|---|---|---|---|
| Digit-sprite number drawing | 17 × 415, 16 × 260, 14 × 253, 11 × 439, 7 × 523 | bank 1 0x0AF21A (Happy Night) | variants of "draw a score with digit sprites" (`div`/`mod` by 10, `draw_sprite_pair`); each game was built with the whole set and uses one or two |
| Screen clear | 12 × 35 | bank 2 0x048AF8 (Bomb Man) | black palette, clear TEXT, clear sprites: the template's state-0 helper, unused where the game has its own |
| TV picture trims | 48 × 43 | bank 0 0x0A4974 | each adds a step to the low byte of one TV encoder register 0x7080–0x7088 (saturation, hue, brightness, …), clamped to 0..0xFF: TV picture-adjust helpers. These registers were first read as STN LCD registers; see [hardware.md "TV output"](../docs/hardware.md#tv-output-and-lcd-timing) |
| TFT panel set-up | 7 × 368, 221, 209, 150, 127; 6 × 115 | bank 0 0x08287C–0x082DCF | command/data writes through 0x7050/0x705B (the TFT controller port) and a GPIO helper they call (0x082DCF in bank 0). Only `lcd_panel_init` (0x04FE4B) is reached, so these look like drivers for other panels *(inferred)* |
| Table-driven register writers | 7 × 428, 7 × 211, 6 × 294, 7 × 106, 7 × 94 | bank 2 0x07F6BB | read words from ROM tables (`far_read_word`); the largest also calls `delay_100` and `lcd_write_reg`: more panel set-up *(inferred)* |
| TEXT-layer accessors | 13 × 25, 7 × 49, 7 × 46, 7 × 38, 7 × 33, 7 × 30, 7 × 26, 7 × 24, 6 × 71 | bank 2 0x04CF40 | get/set of TEXT control and attribute fields (`text_get_ctrl`, `text_set_attr`, ...) that the games never need |
| SPU driver extras | 12 × 92, 12 × 28, 7 × 23, 6 × 321, 6 × 95, 6 × 89, 6 × 86 | bank 2 0x03ED1C | effect start/stop variants, status and channel-mask helpers of the sound driver |
| Volume setting | 8 × 207 | bank 2 0x082045 | calls `sound_get_volume`, `sound_set_volume` and `sound_set_sfx_volume`; purpose not checked |
| Old exit overlay | 8 × 147 | bank 2 0x085889 | the Back-key pause/exit box written with `key_read_vk` (Back 0x08, Up 0x26, Down 0x28, A 0x41): an earlier version of `exit_overlay_poll` *(code; "earlier" inferred)* |
| Blocking fades | 7 × 464, 7 × 164 | bank 2 0x06EDF1 | fade loops that call `wait_frame` themselves (`sprite_buffer_upload`, `palette_fade_level`) |
| DMA copy helpers | 6 × 580, 6 × 123 | bank 2 0x06B56B | `dma_copy` based copy routines (with `lsl16` address arithmetic) |
| Serial-bus driver, rest | 11 routines, 0x08E524–0x08EB4F | bank 0 | the unreached part of the `sbus_*` serial-device driver (`sbus_init`, `sbus_read_line`, `memcpy16` callers); only the start-up read and write-back (`sbus_read_block`, `sbus_write_block`) are used. It includes a never-called self-test (`sbus_selftest` 0x08EAC9) that sends the challenge `00 01 02` and accepts only a reply scrambled from it (`sbus_expected_reply` 0x08E8AD, `sbus_mix_byte` 0x08E7DD, `sbus_compare3` 0x08EA84): a challenge-response check, not a read-back *(code; see [hardware.md](../docs/hardware.md#serial-bus-on-port-b))* |
| Education feedback, second copy | 1 × (0x03B520 + 0x03B2D7–0x03B5E8) | bank 7 | a second compiled copy of the tick/cross banner and "Achievement" screen module (mode word 0x160F instead of 0x160E) that no game uses |

Many smaller families (21–85 words) are arithmetic and GPIO helpers. The full list is in the
tool's report.

## Single unreached routines worth a look

These are inside one game's code, have no copy elsewhere and are 100 words or more. None of them
was run. Each is listed with what its code touches *(code)*. "Game" means the surrounding
code; where the routine has no name, that attribution is by address *(inferred)*.

| Bank | Address(es) | Game | Size | What the code does |
|---:|---|---|---:|---|
| 1 | 0x0358C2, 0x0353F8, 0x034DAC/0x0350D2, 0x0374BF, 0x0376A1 | [Robot War](games/056-robot-war.md) | 7 165, 873, 2 × 806, 482, 474 | inside Robot War's engine (0x030000–0x0381FF, entered from `robotwar_play_a`); the first has a 730-word stack frame; the last two read the D-pad/A into the game record at [0x218A] |
| 1 | 0x04B17E | [Crossing](games/084-crossing.md) | 787 | draws sprites from the record at [0x218B], plays effect 110 |
| 1 | 0x080183–0x081A62 (8 routines) | [Happy Night](games/065-happy-night.md) | 855 | state and level variables 0x1600/0x1601/0x160D, sprite drawing |
| 1 | 0x092989, 0x092A5F, 0x092B61, 0x093980 | [Gather Eggs](games/052-gather-eggs.md) | 696 | the last plays effects 32, 33 and 34 |
| 3 | 0x078E74, 0x0790C1, 0x07931E | [Silversphere](games/272-silversphere.md) | 1 369 | two near-identical routines on 0x19F9/0x19FC with effect 12; one on 0x161B–0x1621 |
| 3 | 0x060F43 | [Ice Hockey](games/029-ice-hockey.md) | 473 | draws sprites through the record at [0x2184] |
| 3 | 0x039900 | [Hell Marksman](games/269-hell-marksman.md) | 222 | sprites, variables 0x19E3–0x19EE |
| 4 | 0x0658C0, 0x065A5E, 0x065B83 | [Jumping Boy](games/075-jumping-boy.md) | 695 | variables 0x162C, 0x163B–0x1649 |
| 4 | 0x078B8A | [X-Training](games/224-x-training.md) | 664 | `rand`, variables 0x1612/0x1616/0x1617 |
| 4 | 0x053A4D, 0x053AF2 | [Crazy Fighter](games/071-crazy-fighter.md) | 381 | sprites, 0x1636, 0x1B84/0x1B86 |
| 5 | 0x068BD9–0x069434 (6 routines); by address also 0x06A6AD–0x06BB22 and 0x06D148 | [Earth Shaker](games/428-earth-shaker.md) | about 3 100 | `rand` users, effect 90, sprite drawing, one 1 248-word routine |
| 5 | 0x03D623 | between Balance Ball and Monkey Brothers | 7 431 | `div_s32`/`lsl32` only: a large computation |
| 5 | 0x04BC5F | between Monkey Brothers and Fly Through Flowers | 906 | `isqrt32`, `mul32`: geometry |
| 0 | 0x0770DA | Test mode | 952 | next to `test_mode_button_test`; probably part of the known unused Button Test screens ([test mode](menu/test-mode.md)) *(inferred)* |

The per-bank lists, including the smaller ones, are in the tool's report.

## Switch states

Constant-store analysis gives few clean results. For the 32 switches with "cases no constant
store selects" the case code was read. Most are not content:

- Empty `case n: break;` and difficulty or level tables (e.g. Tennis 0x080D08, Tank Spk
  0x079736) are not screens.
- **Flag Match** state 3 (`sub_046151`, bank 2) looked unused: no store writes 3, and a watch of
  [0x1601] shows 0 → 1 → 2 → 4. But the routine is also called directly from 0x04796E, so its code
  runs anyway *(observed)*. This is the kind of false candidate the list contains.
- **Glide Object** states 7–9: see above.
- **Gather Eggs** (bank 1): 0x093257–0x093268, 18 words before the common exit of
  `gathereggs_catch_object` (0x09317E), are a second copy of case 0 (+100, popup frame 0) that no
  entry of the switch table 0xA0B7 reaches *(code, tenth naming pass)*; a break on 0x093257 never
  stopped in a 3 000-frame run with eggs caught *(observed)*. A compiler leftover with nothing to
  show, since case 0 has its own live copy *(inferred)*. See [Gather Eggs](games/052-gather-eggs.md).

The weaker list (switches that also have computed stores, 285 of them) mostly reflects
`level++`-style progressions and was not worked through.

## Key combinations

| Game | Where | Keys | What happens |
|---|---|---|---|
| [Monkeys](games/051-monkeys.md) | bank 2 0x05F34B | A + B held | level skip (known) |
| [Balance Ball](games/421-balance-ball.md) | bank 5 0x03C464 | A + B held | holes and goal ignored (above) |
| [Mine](games/040-mine.md) | bank 0 0x08CED3 | A + B held | lights the 3 × 3 cells around the cursor *(observed)*: a Windows-style "chord", a normal control that was not documented, not unused content |
| [Golf](games/012-golf.md) | bank 0 0x05DAE8–0x05DB24 | key 4 held with key 10 in state 1 or 2 | counters 0x172D/0x172E/0x1732; part of the swing input *(inferred)*, not examined |
| On Fire | bank 1 0x03DE33–0x03DE9C | two D-pad directions | diagonal movement |
| Test mode | bank 0 0x076857/0x07686B | Up + Left, A + B | inside the test mode code |
| every bank's `main_init` | e.g. bank 2 0x0800FE | Up + Left, A + B, A + Back, both volume keys | the test-mode entry check, copied into every game bank ([test mode](menu/test-mode.md)) |

## Needs a human

- The single unreached routines in the table above have not been run. Making them run means
  finding their arguments and the state they expect, game by game.
- Which Family Sport TV console (if any single one) the motion-remote screens were made for: the
  sources above name the series, not a model.
- Balance Ball's hole rule: why the ball crossed the bottom-left hole without effect in both
  scripted runs.
- Unused entries in the sound, sprite and text tables: the tool lists the constant sound numbers
  each game plays, but the library formats are not decoded far enough to list the entries nobody
  plays.
- Real hardware: everything here was seen in the emulator only.
