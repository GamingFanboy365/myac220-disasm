# Hardware notes (non-PPU)

Findings about the board, worked out from what the bank-0 menu code does.
Addresses are 22-bit CPU word addresses in bank 0 unless stated. "Confirmed"
means it was checked by running the code in the in-house emulator.

## GPIO

Each port has four registers: data (+0), buffer (+1), direction (+2) and
attribute (+3). Port A = 0x7860, B = 0x7868, C = 0x7870, D = 0x7878.

### Port B: power and battery sense

| Bit | Mask   | Meaning | Evidence |
|-----|--------|---------|----------|
| 5   | 0x0020 | **Low-battery detect.** 1 = battery low, 0 = OK. | `battery_sample` at 0x09FF04 (confirmed) |
| 6   | 0x0040 | Power/standby sense. 1 = the menu powers the system down (writes 0xA00A to 0x780E). | check at 0x0A5F97 (confirmed) |

The battery level is just this one input pin, not an ADC reading, so it has two states.

### Port C: buttons (active low)

| Bit | Mask  | Button |
|-----|-------|--------|
| 0   | 0x001 | Volume key |
| 1   | 0x002 | Volume key |
| 5   | 0x020 | Up |
| 6   | 0x040 | Down |
| 7   | 0x080 | Left |
| 8   | 0x100 | Right |
| 9   | 0x200 | A |
| 10  | 0x400 | B |
| 11  | 0x800 | Back (opens the in-game pause/exit dialog) |
| 12  | 0x1000 | unknown key; polled into 0x703C bit 0 when 0x215D bit 0 is set (read from the code) |

Key state is kept per key at RAM 0x201D + index in the menu (0x2022 + index in the game
banks; see [memory-map.md](memory-map.md)) (0 idle, 1 released, 2 held, 3 newly
pressed), and read by the lookup at 0x0A4499. Indices *confirmed* with the test-mode check:
Up 0, Left 2, A 4, B 5, Back 0x0C, volume keys 0x1C and 0x1D. Separately, the port scan
`input_scan` (0x0A432D) labels the buttons with numbers that follow the Windows virtual-key
codes (0x25–0x28 arrows, 0x41 'A', 0x42 'B', 0x08 Back, 0x0D) (read from the code). The volume
keys step the volume through 0, 0x1F, 0x3F, 0x5F and 0x7F (0x0A39AF, read from the code).
Holding both at power-on opens the test mode (*confirmed*; see
[menu.md](menu.md#test-mode-hidden)).

### Port D: flash bank select

Port D bits 15, 1 and 2 drive the flash's top address lines and select one of the eight
16 MiB program images: bank bit 0 = port D bit 15,
bank bit 1 = port D bit 1, bank bit 2 = port D bit 2. The menu's launcher (see
[menu.md](menu.md)) builds exactly this from a program ID (`bank = id >> 4`) and also makes
bit 3 an output. Confirmed by launching games in all seven game banks from the menu.

## Battery indicator (menu)

The top-right battery icon works as follows.

1. **Sampling.** `battery_sample` (0x09FF04) reads port B and tests bit 5. It turns the
   pin into a fake 8-bit "voltage" in 0x2042: **0xF7 when the pin is high (low battery)** and
   **0xFD when it is low (OK)**.
2. **Bucketing.** The sample is compared with the four thresholds at 0x008B07–0x008B0A
   (0x00FC, 0x00FA, 0x00F8, 0x00F6). The count for the matching bucket goes up: 0x2166 for
   above 0xFC, then 0x2167, 0x2168, 0x2169, and 0x216A for 0xF6 or below.
3. **Decision.** After three samples (counter 0x2041), the bucket with the highest count
   becomes the battery state in **0x203F**. A tie goes to the higher bucket.
4. **Drawing.** `menu_draw_battery` (0x0A40DD) switches on 0x203F through the jump table at
   0x0083D9:

   | 0x203F | Draw-table index | Icon |
   |--------|------------------|------|
   | 0 | none | no icon |
   | 1 | 3 | white empty shell |
   | 2 | 4 | green empty shell |
   | 3 | 5 | red empty shell |

   It then calls `draw_sprite_pair` (0x0895A5). That function DMA-copies an 8-word, two-sprite record
   (the shell plus the terminal nub) from the table at 0x1E6D66 into sprite slots 251–252 of the
   RAM sprite buffer. The position is (0x116, 0x22), in top-left coordinate mode.
5. **Blinking.** A frame counter mod 90 (0x5A) is taken. When it is above 60 (0x3C), the icon is
   not drawn. The red icon therefore shows for 61 frames and hides for 29, about a 1.5 s cycle
   (confirmed: shown on frames 69–127, 157–217, 247–307…).

Because the pin only produces 0xFD or 0xF7, the state is always **0** (no icon) or **3** (red).
States 1 and 2 are unreachable. See [the menu's unused content](../wiki/menu/unused-content.md).

Sprite graphics for the icon are in the sprite segment 0x1E6758, as 4 bpp 16×16 characters
using palette 15:

| Char | Contents |
|------|----------|
| 1 | battery terminal nub (8×16) |
| 2 | white shell |
| 3 | green shell (colour 0xA = 0x6F61) |
| 4 | red shell (colour 0xB = 0x7C00) |

### Emulator

`myac220emu` holds port B bit 5 low (battery OK) by default; `-L` simulates a low battery.
Before this was found, the pin floated high and the menu showed a blinking red battery.

## Time sources and game clocks

Markers: *(code)* = read from the disassembly (CPU addresses, bank named); *(observed)* = seen in
`myac220emu` with the user's own dump; *(vendor)* = GeneralPlus document; *(inferred)* = a
conclusion not checked directly.

### Interrupts and timers

- Vector table, all eight banks *(code, read from the dump)*: 0xFFF5 BREAK, 0xFFF6 FIQ, IRQ0–IRQ3
  (0xFFF8–0xFFFB) and IRQ6–IRQ7 (0xFFFE–0xFFFF) all point to 0xF869, which is a lone `RETI`
  (0x9A98). Only IRQ4 (SPU beat; 0x80C6, bank 3 0x8295) and IRQ5 (PPU; 0x800B, bank 3 0x81DA)
  have handlers. A timer or TimeBase interrupt would therefore do nothing.
- Register bases in the vendor header `GPL951_Body.h` (the [H] source of docs/spu.md) *(vendor)*:
  interrupt control 0x78A0, TimeBase 0x78B0 (TimeBase A 1–4 Hz, B 8–64 Hz, C 128–1024 Hz),
  timers 0x7A00. The GPL16250's own map is not documented in our sources; this is the same-family
  part.
- First-access I/O traces (`-t`, 900 frames, with A presses) of Basketball 28, Ice Hockey 29,
  Swim 24, Racing 25, Run 23, Fencing 20, Crazy Moto 252, Mini Fighter 256 and City Battle 292
  show no read or write of 0x78A0–0x78BF or 0x7A00–0x7A7F *(observed)*. The only PPU IRQ source
  they enable is vblank: every write to 0x7062 in Basketball, Ice Hockey and Mini Fighter is
  0x0001 *(observed)*.
- So the only time bases the games have are the vblank IRQ (frame counter RAM 0x2044, bank 3
  0x204A, +1 per IRQ5) and the SPU beat IRQ. Timers are not emulated, and none of the games
  checked needs them.

### Game clocks

Every game clock checked counts game-loop passes. The loop is paced by `wait_frames(n)` (bank 0
0x0A6E50, bank 3 0x0AFF98, bank 4 0x03FFB8): it returns once n frames have passed since its last
return, or one frame later if the loop overran *(code)*. In the emulator these games use 1.5–12 %
of each frame outside the wait loop, so none of them overruns *(observed, cycle count of the
emulator's own timing model)*.

| Game | Loop | Clock code | Ticks per displayed second | At 60 Hz vblank |
|------|------|------------|----------------------------|-----------------|
| Mini Fighter 256 (bank 3) | `wait_frames(2)` | 0x054C99–0x054CBA: sub-counter reloaded with 0x1E, then seconds 0x163B − 1 | 30 | real time |
| Basketball 28 (bank 0) | `wait_frames(2)` | 0x08AB9B–0x08ABAC: 0x1691 + 1, at > 0x3B seconds 0x168F − 1 | 60 | 2× slow (120 frames per second, observed) |
| Ice Hockey 29 (bank 3) | `wait_frames(1)` | 0x063A2E–0x063A63: [0x2184]+7 + 1, at > 0x77 seconds − 1 (0x1605) | 120 | 2× slow (120 frames per second, observed) |
| Swim 24 (bank 4) | `wait_frames(1)` | 0x085421: milliseconds 0x1604 += 0x20 / 0x22 / 0x25 (by event 0x1608), at > 999 seconds 0x1603 + 1 | 27–31 | about 2× fast (28 frames per second with 0x25, observed) |

- Mini Fighter and Ice Hockey are in the same program bank and use the same frame wait and the
  same vblank counter, yet count 30 and 120 frames per second. No single frame rate makes both
  right, so the slow Ice Hockey clock (and Basketball's, which has the same SCORE / clock / GOAL
  HUD) comes from the game code, not from the emulator *(inferred)*.
- Swim adds a fixed 32–37 ms per pass, with a different step per event, which looks like a scaled
  race clock rather than real time *(inferred)*. It would run in real time only if each pass took
  two frames on hardware; in the emulator a pass takes about 12 % of a frame, so that would need a
  CPU about 8× slower than the emulator's model (2 + instruction length cycles at 96 MHz). That is
  not ruled out, because the emulator's instruction timing is not cycle-accurate *(open)*.
