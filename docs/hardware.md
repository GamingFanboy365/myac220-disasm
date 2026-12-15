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

The same two pins also carry a bit-banged I2C bus: bit 5 is SCL and bit 6 is SDA. See
[Serial bus on port B](#serial-bus-on-port-b).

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
| 12  | 0x1000 | not a button: AV-out plug sense. Low turns the TV encoder on (0x703C bit 0). See [TV output](#tv-output-and-lcd-timing) *(code, observed; the plug is inferred)* |

Key state is kept per key at RAM 0x201D + index in the menu (0x2022 + index in the game
banks; see [memory-map.md](memory-map.md)) (0 idle, 1 released, 2 held, 3 newly
pressed), and read by the lookup at 0x0A4499. Indices *confirmed* with the test-mode check:
Up 0, Left 2, A 4, B 5, Back 0x0C, volume keys 0x1C and 0x1D. Key index 0x0A (0x18 for
player 2) has no known button: Golf's swing input counts its states while A is held
(0x05DAC1), Darts counts it (0x072E30) and Tennis keeps a history of it (0x05ABDA), all in
bank 0. That fits a swing sensor on a motion controller, which the menu's unused
controller-grip and swing-warning screens also point to (*inferred*, unconfirmed). Separately, the port scan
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

These pins are probably memory-bus pins turned into GPIO *(inferred)*. Before it drives them,
the launch stub clears the chip-select 1–4 enables in 0x7840 and the top address-pin enable in
0x7841. On the sibling GPL162004A, chip selects 1–3 share port D bits 1–3 and address pin XA23
shares port D bit 15 ([D162] p.5). See
[Memory controller](#memory-controller-0x78200x7841).

Port D bit 4 is read once by `hw_config_init` (0x0A13FD). It picks the TV standard: 0 → NTSC
table entry 1, 1 → PAL table entry 4 (see [TV output](#tv-output-and-lcd-timing)) *(code)*. It is
probably a board strap *(inferred)*.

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

`myac220emu` holds port B bit 5 low (battery OK) by default; `-B` simulates a low battery (this
option was `-L` until savestates took that letter).
Before this was found, the pin floated high and the menu showed a blinking red battery.

## Serial bus on port B

Markers: *(code)* = read from the disassembly (bank 0 CPU addresses); *(observed)* = seen in
`myac220emu` with the user's own dump (I/O trace or `MYAC_SBUS_TRACE=1`); *(inferred)* = a
conclusion not checked directly; *(vendor)* = GeneralPlus document. No vendor document for this
device or for the GPIO pull-up behaviour was found (searches for GeneralPlus/Sunplus GPIO tables
turned up only the register names in `GPL951_body.inc`, lines 314–351 of
<https://github.com/GMMan/unsp-monitor/blob/master/GPL951_body.inc>: data +0, buffer +1, dir +2,
attrib +3 *(vendor)*), so the pin model below is an assumption.

### Summary

- **Protocol: I2C, bit-banged by the CPU** *(code, observed)*. Port B bit 5 (0x0020) is SCL and
  bit 6 (0x0040) is SDA. START = SDA falls while SCL is high, STOP = SDA rises while SCL is high,
  8 data bits MSB first, then an acknowledge clock. The master drives a line by making it an
  output (direction 0x786A and attribute 0x786B bit set) and writing the level to the **buffer**
  register 0x7869; to read, it makes SDA an input and reads the data register 0x7868.
- **Device: one device at 7-bit address 0x7A** (address bytes **0xF4** write, **0xF5** read)
  *(code)*. Neither transfer sends a memory address, so the device must start at its first byte
  after every START *(inferred)*. 0x7A is not an address of the common 24Cxx serial EEPROMs, so the
  kind of chip is not known. The same two pins are the power-switch sense (SDA, polled by
  `power_switch_check` 0x0A5F95 and the menu's frame callback 0x0A4547) and the low-battery sense
  (SCL, `battery_sample` 0x09FF04), and `power_switch_check` sends 50 clock pulses on SCL after
  checking the switch (0x0A5FCB–0x0A5FD9). A power-management microcontroller that also stores the
  configuration would explain all of this *(inferred, not checked)*.
- **Content: a configuration record, not save data** *(code)*. It is a list of 3-byte records
  (tag, high, low): `08 00 LL` (LL = total length in bytes, header and end record included),
  setting records, and the end record `88 F0 0F`. `config_read` (0x04FD25) copies tags 0x31–0x36
  into 0x2181–0x2186 (music volume 0x33, sound-effect volume 0x34, volume-key swap 0x35; see
  [memory-map.md §3.6](memory-map.md#36-config-words-0x21810x2186)); `lcd_panel_init` (0x04FE4B)
  also walks the record (it tests for tags 0x08 and 0x43) before it programs the TFT registers.
- **When: once, at the menu's cold start** *(code, observed)*. `main_init` (0x0A14B4) calls
  `hw_config_init` (0x0A13CF) only when the first screen is the boot screen (0x214F = 1 and
  0x2151 = 1, call at 0x0A14DF). `hw_config_init` calls `sbus_read_block(0)` at 0x0A141A,
  `config_read(0)`, `lcd_panel_init(0)`, then `sbus_write_block(0)` at 0x0A1434, which writes the
  block just read back unchanged. Nothing changes the buffer at RAM 0x0000 between the two calls.
- **Nothing else uses it** *(code)*. `sbus_read_block` and `sbus_write_block` have one caller
  each (above). The driver exists only in bank 0: the pin table code (`R1 = 0x7860`,
  `[var] = R1`, `R1 = 0x7861`) occurs once in the whole flash, at 0x08E0FE in bank 0. The game
  banks never touch the bus, so **no game keeps high scores or settings on it**, and volume
  changes made with the volume keys are not written back *(observed: with `-E`, pressing the
  volume keys changes 0x214A/0x214B, and the image file is byte-identical after the run)*.

### Driver routines (bank 0)

| Address | Suggested name | What it does | Evidence |
|---------|----------------|--------------|----------|
| 0x08E0C0 | `sbus_init(port, sda_bit, scl_bit)` | Selects the port through the jump table at 0x8B0B (letters 'A'–'E' → 0x7860/0x7868/0x7870/0x7878/0x7880 into 0x216D–0x2170); 0x2171/0x2172 = 32-bit mask `1 << scl_bit`, 0x2173/0x2174 = `1 << sda_bit`. Called as `sbus_init('B', 6, 5)` | code; *observed* 0x2171 = 0x0020, 0x2173 = 0x0040 |
| 0x08DF90 | `sbus_lines_output` | Sets attribute and direction bits of both lines (output). Because the masks are 32-bit, it also writes the next register up (e.g. 0x786C) with the high half (0) | code, observed (this is why 0x786C shows up in I/O traces) |
| 0x08E03F | `sbus_sda_input` | Clears the direction bit of SDA (input), attribute set | code, observed |
| 0x08E0A4 | `sbus_delay(n)` | Busy loop of n × 30 | code |
| 0x08E161 | `sbus_start` | If the lines are not both high, clocks out a STOP first (bus recovery); then SDA low while SCL high, then SCL low | code, observed |
| 0x08E2EE | `sbus_stop` | SDA low, SCL high, SDA high | code, observed |
| 0x08E365 | `sbus_write_byte(b)` | 8 bits MSB first on SDA, one SCL pulse each | code, observed |
| 0x08E46F | `sbus_read_byte` | SDA input; 8 × (SCL high, sample 0x7868 bit 6, SCL low) | code, observed |
| 0x08E5FA | `sbus_wait_ack` | SDA input, one clock, returns the sampled level (0 = ACK). The callers ignore it | code |
| 0x08E688 | `sbus_send_ack` | SDA output low for one clock | code |
| 0x08EBF8 | `sbus_read_block(buf)` | START, 0xF5, then 3 bytes per record with an ACK after every byte (also the last one: no NACK), until `88 F0 0F` or more than 0x3FF bytes; STOP | code, observed |
| 0x08ED06 | `sbus_write_block(buf)` | START, 0xF4, then the record bytes, each followed by an ACK clock; the count comes from the header (`high + low`, decremented by 3 per record), capped at 0x3FF; STOP | code, observed |

Unreached part of the driver (the "serial-bus driver, rest" family in
[the unused-content scan](../wiki/unused-content-games.md); never called, read only):

| Address | Suggested name | What it does | Evidence |
|---------|----------------|--------------|----------|
| 0x08E719 | `sbus_run_script(port, sda, scl, out, in, ...)` | Interprets a list of (opcode, argument) words: 0x64 START (0x08E758), 0x65 write the argument byte (0x08E75C), 0x66 write `in[arg]` (0x08E76D), 0x67 send ACK (0x08E787), 0x68 (0x08E7BD, presumably NACK/no-ACK), 0x69 wait ACK into `out[arg]` (0x08E78B), 0x6A read a byte into `out[arg]` (0x08E7A4), 0x6B end (STOP and delay). Jump table at 0x8B30 | code |
| 0x08E90E | `sbus_write3` | Runs the script at 0x8B37: START, 0xF4, write 3 bytes, ACK checks; retries up to 0x14 times | code (script words) |
| 0x08E9DB | `sbus_read3` | Script at 0x8B4D: START, 0xF5, read 3 bytes (ACK, ACK, last without ACK) | code |
| 0x08EA84 | `sbus_compare3(challenge, reply)` | Computes the expected reply for the challenge with `sbus_expected_reply` (call at 0x08EA8F) and returns non-zero when the 3 bytes read match it | code |
| 0x08EAC9 | `sbus_selftest` | Writes the challenge `00 01 02` (`sbus_write3`, call at 0x08EB1C), reads 3 bytes (`sbus_read3`, 0x08EB22) and checks them with `sbus_compare3` (0x08EB2B); result in 0x216B (1 = pass), tries counted in 0x216C (gives up after 99) | code |
| 0x08EB4F | `sbus_read3_dev72` | Script at 0x8B61: START, **0xE5** (address 0x72, read), read 3 bytes; up to 21 tries; returns them. A second device address that no reached code uses | code |
| 0x08E7DD | `sbus_mix_byte(b)` | 8-bit scrambler: (b & 0x0F) + 1 rounds of b = (b + 1) ^ 0x12, then b ^= b >> 7; then b = 0xAA − b if b & 3, else b + 0xBB; returns b + 1. Only caller `sbus_expected_reply` | code |
| 0x08E8AD | `sbus_expected_reply(in[3], out[3])` | out0 = mix(in0); out1 = in1 − mix(out0 + 2); out2 = 2 × mix(in2 − 1) + out1 (all bytes). Calls `sbus_mix_byte` at 0x08E8B9, 0x08E8CF and 0x08E8F0 | code |
| 0x08E524 | — | Bit helper of the script engine: clocks and samples SDA in a loop of 8 | code |

**The self-test is a challenge-response check, not a read-back** *(code)*. `sbus_selftest` does
not expect the device to return the bytes it was sent: `sbus_compare3` passes only when the reply
equals `sbus_expected_reply(00 01 02)`, a value scrambled from the challenge by `sbus_mix_byte`.
An earlier version of this section read 0x08E7DD/0x08E8AD as byte pack/split helpers and the test
as a write and read-back of three bytes; both readings were wrong. Like the rest of this table,
the self-test is never called, so the firmware never performs the check.

### What the emulator does

`src/eeprom.c` models the device as 1 KiB, sequential from offset 0 after every START,
acknowledging address 0x7A and every byte, with no clock stretching and no write delay.
`myac220emu -E FILE` attaches it with the image in FILE (a missing file is a blank, all-0xFF
device; `-E /dev/null` is a blank device that is not kept) and writes the image back at exit.
`MYAC_SBUS_TRACE=1` logs every START/STOP and byte.

Without `-E` no device is modelled, as before: SDA then reads as the power-sense level (0), so
the menu reads 1026 zero bytes, writes 1026 zero bytes back, keeps its default settings and
finishes `hw_config_init` at frame 48. This keeps all earlier frame numbers valid.

Results *(observed, menu cold boot)*:

| Device | `hw_config_init` done | First sound | Settings |
|--------|----------------------|-------------|----------|
| none (default) | frame 48 | frame 64 | defaults (music/effects volume 0x3F, 0x215D = 0x17) |
| blank (`-E` new file) | frame 36 | frame 52 | defaults; image stays all 0xFF (510 bytes written back) |
| image `08 00 18 31 00 01 32 00 00 33 00 1F 34 00 1F 35 00 01 36 00 08 88 F0 0F` | frame 2 | frame 18 | music and effects volume 0x1F (menu audio RMS 204 instead of 313 over 10–20 s), 0x2185 = 1 sets 0x215D bit 6 (0x57: volume keys swapped); image unchanged after the run |

A real unit presumably holds a valid record, so it boots in a few frames and with its own
settings; the default values in RAM (0x2181–0x2186) are only the fallback when the first record
is not `08` *(inferred)*.

Pin model in the emulator (ASSUMPTION, no vendor table found): a line is driven by the CPU when
its direction bit is set, at the level last written to the data or buffer register; otherwise it
is released (high). The bus level is the AND of the CPU and the device. A read of 0x7868 with SDA
as an input returns the device's level between START and STOP, and the power-sense level outside
transfers.

## System control, clock and memory controller

Markers: *(vendor doc)* = stated in a GeneralPlus document below; *(code)* = read from the
disassembly (bank 0 CPU addresses unless stated); *(observed)* = seen in `myac220emu` with the
user's own dump (`-t` I/O trace, `MYAC_BREAK_PC`); *(inferred)* = a conclusion not checked
directly.

### Sources

No GPL16250 document was found (searches for a GPL16250 datasheet or programming guide found
none). The register names below come from sibling chips. A name is used only when the sibling
has the register at the same address **and** the values the ROM writes decode sensibly with the
sibling's bit layout.

| Tag | Document | Used for |
|-----|----------|----------|
| [P162] | GeneralPlus, *GPL162002A/162003A Programming Guide* V1.0, Dec. 20, 2006. <https://archive.org/details/gpac800> (file `7164807.pdf`; same MD5, b8f7fa47…, as the copy read here). Printed page N = PDF page N. | Ch. 3 "System Control" p.13–23, ch. 4 "Memory" p.24–41 |
| [R162] | GeneralPlus, *GPL162004A-507A/GPL162005A-707A Code Reference Manual* V1.0, Dec. 31, 2008. <https://archive.org/download/gpac800/GPL162004A-507A_162005A-707AV10_code_reference-20147131205102.pdf> | Boot-header fields p.12–13, NOR boot p.20–21, clock fields p.23 |
| [D162] | GeneralPlus, *GPL162004A Advanced 16-Bit SoC with μ'nSP 2.0* datasheet, Preliminary V0.5, Jun. 27, 2008. <https://github.com/ctxis/Furby/blob/master/datasheets/GPL162004A.pdf> | Features p.4, pin list p.5, PLL and cache p.11 |
| [H] | GeneralPlus `GPL951_body.inc` V1.4 (the header docs/spu.md cites). <https://github.com/GMMan/unsp-monitor/blob/master/GPL951_body.inc> | Names at 0x7807–0x7819, 0x7050–0x706F, 0x7080 |
| [G] | GeneralPlus *GPL32900A Programming Guide* V0.1, Dec. 21, 2010 (as in docs/ppu.md; no public URL re-verified) | TV encoder ch. 28 p.527–536, TFT show window p.463–464 |
| [M] | My Arcade Go Gamer Portable user manual, <https://www.manualslib.com/manual/1355806/My-Arcade-Go-Gamer-Portable.html> | "AV OUT" port (2.5 mm to AV cable, not included); p.5 "Setting Up The Unit With A Television" |

### Register summary

| Address | Vendor name | ROM use | Meaning | Status |
|---------|-------------|---------|---------|--------|
| 0x7807 | P_Clock_Ctrl [P162 p.13, p.15–16], [H] l.212 | 0x8418 at start-up and in the sleep stub | System clock control (decoded below) | *(vendor doc)*, *(code)* 0x00F813 |
| 0x7808 | P_LVR_Ctrl [P162 p.18], [H] l.226 | 0x22 in the sleep stub only | Bit 1 = LVROFF: low-voltage reset off ([H] `C_LVR_OFF` 0x0002). Bit 5 is reserved in [P162]; its use here is UNKNOWN | *(vendor doc)*, *(code)* 0x0A73E4 |
| 0x780E | P_SLEEP [P162 p.20] | 0xA00A in the sleep stub | "Write 0xA00A to enter standby mode (stop all clock source)"; waking up resets the system. A wrong value sets the MPE flag and resets ([P162 p.14]) | *(vendor doc)*, *(code)* 0x0A73E8 |
| 0x780F | P_State / P_Power_State [P162 p.20–21], [H] l.274 | Start-up polls bits 2:0 | Current power state: 0 clock change, 1 slow, **2 fast PLL**, 3 32768 Hz, 4–7 wait/halt/sleep. Default 1 | *(vendor doc)*, *(code)* 0x00F80A; *(observed)* emulator returns 2 |
| 0x7810 | P_BankSwitch_Ctrl [P162 p.38–39], [H] l.275 `P_BankSwitch` | seg >> 5 for far reads | Bits 5:0 = bank. Bank n shows physical words n × 0x200000 … +0x1FFFFF at CPU 0x200000–0x3FFFFF; default 1 | *(vendor doc)*, *(code)* 0x08529E |
| 0x7817 | P_PLLN [P162 p.18]; [H] l.276 `P_PLL_Sel` | 0x20 at start-up, 0x10 in the sleep stub | Fast-PLL output = PLLN × 3 MHz: 0x20 = **96 MHz**, 0x10 = 48 MHz (the default) | *(vendor doc)*, *(code)* 0x00F80F |
| 0x7819 | P_Cache_Ctrl [H] l.282–292 | 2, wait bit 1 = 0, 0x1D, 0x11, wait bit 0 = 1 | Instruction-cache control (below) | *(vendor doc)* name and bits from [H] only, *(code)* 0x00F82F |
| 0x7820 | P_MCS0_Ctrl [P162 p.29–30] | 0x7F8B; 0xFF8D in the test-mode checksum | Chip select 0 (the flash): size, device type, wait states | *(vendor doc)*, *(code)* 0x00F81C, 0x00ECE3 |
| 0x7821–0x7824 | P_MCS1_Ctrl … P_MCS4_Ctrl [P162 p.29–33] | 0x0047 each | Chip selects 1–4 | *(vendor doc)*, *(code)* 0x00F820 |
| 0x782D | P_RAW_WAR, "Write/Read Timing" [R162 p.13] | Start-up sets bits 3:0 to 5 and keeps the rest | Memory write/read timing. [R162] gives the name and address only; the bit layout is UNKNOWN | *(vendor doc)* name, *(code)* 0x00F803 |
| 0x7840 | P_Mem_Ctrl [P162 p.37] | Launch stub keeps bit 0 only | Memory pin enables: bit 0–4 MCS0–MCS4, bit 6 RD, bit 7 WE. 0 = the pin is GPIO. Default 0x00CF | *(vendor doc)*, *(code)* 0x0A76C2 |
| 0x7841 | P_Addr_Ctrl [P162 p.37–38] | 0x01FF = cold boot; launch stub clears bit 8 | Address-pin enables, 0 = the pin is GPIO (below) | *(vendor doc)* for the name and the 7-bit sibling layout; 9 bits here *(code)* |

Address matches and mismatches with the siblings:

- 0x7807, 0x7808, 0x780E, 0x780F, 0x7810, 0x7817 and 0x7820–0x7824 are at the same addresses in
  [P162] and, where present, in [H] and [R162 p.12–13, p.23].
- 0x7817: [H] gives a 5-bit field (`C_PLL_Sel_Mask` 0x001F), which cannot hold 0x20. [P162]
  gives 7 bits and [R162 p.23] says "PLL clock, valid bit0~bit5". The ROM's 0x20 only fits the
  wider layout. [D162 p.11]: the fast PLL runs "15MHz ~ 96MHz (3MHz per step)", the same
  PLLN × 3 MHz rule.
- 0x7819: only [H] defines it. [P162] has no register there (its 0x7818 is P_PLLWaitCLK).
- 0x782D and the SDRAM registers 0x782F, 0x783A–0x783E exist in [R162] but not in [P162].
- CS0 starts at CPU 0x030000 in [P162 p.28]. In [R162 p.20–21] NOR flash on MCS0 starts at
  0x20000, as on this chip ([memory-map.md §1](memory-map.md#1-cpu-address-map)).

### Clock start-up

`crt0_reset` (0x00F800, the same code in all eight banks *(code)*) does exactly the steps
[P162 p.18] gives for changing the PLL: set PLLN, set FAST, poll the state register.

1. 0x782D bits 3:0 = 5 (P_RAW_WAR; meaning UNKNOWN).
2. Wait until 0x780F bits 2:0 ≠ 0 ("clock change state").
3. 0x7817 = 0x20 → fast PLL 96 MHz.
4. 0x7807 = 0x8418. With the [P162 p.15–16] layout:

   | Bit | Name | Value | Meaning |
   |-----|------|-------|---------|
   | 15 | FAST | 1 | fast PLL on ([H] `C_PLL_Fast_En` 0x8000) |
   | 14 | C32K | 0 | CPU on the PLL, not 32768 Hz |
   | 10 | C32KOFF | 1 | no 32768 Hz output on IOB0 |
   | 4 | DAPLLEN | 1 | DA/AD PLL on ("before turning on the DA or AD") |
   | 3 | CLK96M | 1 | "current clock is 96MHz" ([H] `C_CLK96M_En` 0x0008) |
   | 2:0 | CLKDIV | 0 | SYSCLK = clock source / 1 |

5. Wait until 0x780F bits 2:0 = 2 (fast state).
6. Chip-select set-up (next section), then the cache.

So the system clock is **96 MHz** *(vendor doc + code)*. CLK96M agrees with PLLN. This matches
the emulator's `CPU_HZ` (src/soc.c). [D162 p.4] gives "up to 96MHz" for the μ'nSP 2.0 core.

### Memory controller (0x7820–0x7841)

P_MCSn_Ctrl layout [P162 p.30]: bits 15:8 SIZE (pages of 64 K words, minus 1), 7:6 device
(0/1 ROM/SRAM, 2 NOR flash, 3 NAND), 5:4 WARWAT (SRAM write-after-read wait), 3:0 WAIT. An
access takes (WAIT + 1) SYSCLK cycles.

| Value | Where | SIZE | Device | WAIT | Access at 96 MHz |
|-------|-------|------|--------|------|------------------|
| 0x7F8B | CS0, start-up | 0x7F → 128 pages = 8 M words = **16 MiB, one flash bank** | NOR flash | 11 → 12 cycles | 125 ns *(inferred from the formula)* |
| 0xFF8D | CS0, test-mode checksum (0x00ECE3) | 0xFF → 256 pages = 16 M words | NOR flash | 13 → 14 cycles | 146 ns |
| 0x0047 | CS1–CS4 | 0 → 1 page | ROM/SRAM | 7 → 8 cycles | 83 ns |

The CS0 size matches the 16 MiB bank that port D selects. Nothing is known to sit on CS1–CS4;
the launch stub turns their pins into port D GPIO *(inferred)*.

**0x7810 (P_BankSwitch_Ctrl)** [P162 p.38–39]: the CPU can address 4 M words. Bank n maps
physical words n × 0x200000 … n × 0x200000 + 0x1FFFFF onto CPU 0x200000–0x3FFFFF; each bank is
2 M words; the default is 1. The ROM's far reads write `seg >> 5` (a 2 M-word unit) and use
DS = 0x20 | (seg & 0x1F) *(code 0x08529E, 0x084219)*, which is exactly this. Bank 1 is the
identity mapping. In the menu, Big Shot Checker (bank 1), Ice Hockey (bank 3) and Swim (bank 4)
the code never selected a bank other than its default: `MYAC_BREAK_PC` on the bank writes
(bank 0 0x0852A5, 0x084220, 0x084447 and the first four in each game bank) never hit
*(observed)*.

**0x7840 (P_Mem_Ctrl)** [P162 p.37]: bit 0–4 enable the MCS0–MCS4 pins, bit 6 RD, bit 7 WE;
0 makes the pin a GPIO. In [P162], MCS0–MCS4 share IOD0–IOD4, and RD/WE share IOB4/IOB3. The
launch stub (0x0A76C2, RAM 0x0500) and the test-mode checksum (0x00ECFC) keep bit 0 only. That
frees port D bits 1–4, and the stub then drives port D bits 1–3 *(code)*. Clearing RD would
stop flash reads on a [P162]-style chip. On the GPL162004A the read and write strobes BKOEB and
BKWEB have no GPIO function ([D162 p.5]), so bits 6–7 probably do nothing here *(inferred)*.

**0x7841 (P_Addr_Ctrl)** [P162 p.37–38]: on the GPL162002A, bits 6:0 enable the address pins
MA17–MA23 (shared with IOD5–IOD11), default 0x007F. The table title says "A17~A25". On this
chip the register reads 0x01FF after power-on: every bank's start-up treats 0x01FF as a cold
boot (bank 0 0x0A6559) *(code)*, so it has 9 bits. On the GPL162004A, nine address pins XA15–XA23
share IOD7–IOD15 ([D162 p.5]). If bit n enables the pin shared with IOD(7 + n), bit 8 is XA23
on port D bit 15 *(inferred)*. The launch stub clears bit 8 and then drives port D bit 15 as
bank bit 0. So the three bank-select lines are a freed address pin (IOD15) and two freed chip
selects (IOD1, IOD2) *(inferred; fits [D162] p.5, not checked on hardware)*.

The cold-boot test works because a reset restores 0x01FF, while the launcher only jumps through
the reset vector and leaves 0x00FF behind *(inferred)*.

### Instruction cache (0x7819)

[H] l.282–292 (`P_Cache_Ctrl`): bit 0 enable, bit 1 clear (reads 1 while clearing), bits 3:2
size (0 = 8 words, 1 = 1 KB, 2 = 2 KB, 3 = 4 KB), bit 4 burst enable. The GPL162004A has a
"4K bytes I-cache" ([D162 p.4, p.11]); [P162] has none.

Start-up *(code 0x00F82F–0x00F843)*: write 2 (clear), wait until bit 1 reads 0, write 0x1D
(burst, 4 KB, enable), write 0x11 (burst, size 0, enable), wait until bit 0 reads 1. Why the
size field goes from 3 to 0 is UNKNOWN. The emulator returns `(value & ~2) | 1` (src/soc.c).

### Power-down (sleep stub)

`power_off` (0x0A3AFB) runs the stub copied from 0x0A738C to RAM 0x0400 *(code)*:

1. Port D bits 1–3, 14 and 15 driven low; port D bit 4 made an input with data bit 1
   (0x0A738C–0x0A73AD).
2. Port C bit 12 made an input, data bit 0; port B bits 5–8 made inputs, data 0.
3. Wait for 0x780F ≠ 0, then 0x7817 = 0x10 (48 MHz) and 0x7807 = 0x8418 again; wait for the
   fast state.
4. 0x7808 = 0x22: low-voltage reset off (bit 1).
5. 0x780E = 0xA00A: sleep. All clocks stop and a wake-up resets the system ([P162 p.20]).

[P162 p.18] says PLLN may be changed only while FAST is 0. The stub changes it with FAST set.
Whether the GPL16250 accepts this is UNKNOWN.

## TV output and LCD timing

Markers and sources as in the previous section.

### TV encoder: 0x703C and 0x7080–0x7088

[G] ch. 28 has a TV encoder with P_TV1_CTRL at byte offset 0xF0 and nine registers at
0x200–0x220. The /4 rule of [ppu.md §0](ppu.md) turns these into **0x703C** and
**0x7080–0x7088**: nine registers for the nine words the ROM writes. [H] instead puts its STN LCD
registers at 0x7080–0x7086 (`P_STN_SEG` … `P_STN_GTG_COM`, l.170–177). The STN names do not fit:
there are seven of them, not nine, and the values the ROM writes are [G]'s recommended TV
values (table below). So these are TV registers *(vendor doc [G] + code)*.

| Address | [G] name (p.528) | Field in user-defined mode (TVSTD = 7), high byte / low byte |
|---------|------------------|------------------------------------------|
| 0x703C | P_TV1_CTRL | control (below) |
| 0x7080 | P_TV1_SATURATION | ACC / saturation |
| 0x7081 | P_TV1_HUE | UV_RATIO / hue |
| 0x7082 | P_TV1_BRIGHTNESS | BLK_LVL / brightness |
| 0x7083 | P_TV1_SHARPNESS | BGP_SOFF / BGP_EOFF |
| 0x7084 | P_TV1_Y_GAIN | AGC / Y gain |
| 0x7085 | P_TV1_Y_DELAY | SC_FREQ0 / H625 |
| 0x7086 | P_TV1_V_POSITION | SC_FREQ1 / VPOS, PAL, SC_RST, PED, Y delay |
| 0x7087 | P_TV1_H_POSITION | SC_FREQ2 / HPOS |
| 0x7088 | P_TV1_VIDEODAC | SC_FREQ3 / CCIR output control |

P_TV1_CTRL bits ([G] p.529–530): bit 0 TVEN, bits 3:1 TVSTD (7 = user-defined), bit 4 NonIntl,
bits 6:5 resolution (0 QVGA 320×240, 1 HVGA 640×240, 2 D1, 3 colour bar). "When TVSTD is
changed, TVEN must be disabled first" (Note 2).

`tv_set_mode(mode, a, b)` (0x0A489F; named `lcd_set_timing` until the TV registers were identified) *(code)*:

1. 0x703C = 0 (TV off, as Note 2 asks).
2. Nine words from the table at 0x8143 + 9 × mode to 0x7080–0x7088.
3. 0x703C = 0x0F | (a ? 0x20 : 0) | (b ? 0x10 : 0): TVEN, user-defined standard, optional
   non-interlaced and HVGA.

Every caller passes a = 0, b = 1, so 0x703C = **0x001F**: TV on, QVGA, non-interlaced. This is
the P_TV1_CTRL value [G] p.535 recommends for "QVGA (Non-interlaced)". The menu's `-t` trace
shows the writes of entry 1 (0x7080 = 0x815E … 0x7088 = 0x2100) *(observed)*.

Table 0x8143 (bank 0) and [G]'s recommended QVGA values (p.535–536):

| Entry | 0x7080 | 0x7081 | 0x7082 | 0x7083 | 0x7084 | 0x7085 | 0x7086 | 0x7087 | 0x7088 | SC_FREQ3..0 |
|-------|--------|--------|--------|--------|--------|--------|--------|--------|--------|-------------|
| 0 | 815E | 5A00 | 8200 | 0000 | 6D4E | 1F10 | 7C00 | F007 | 2100 | 0x21F07C1F |
| 1 (NTSC) | 815E | 5A00 | 7600 | 0000 | 6D4E | 1F00 | 7C00 | F007 | 2100 | 0x21F07C1F |
| 2 | 8161 | 5A00 | 8200 | 0000 | 6D4E | CB10 | 8A00 | 0907 | 2A00 | 0x2A098ACB |
| 3 | 815E | 5A00 | 8200 | 0000 | 6D4E | 27F0 | A500 | F007 | 2100 | 0x21F0A527 |
| 4 (PAL) | 8161 | 5A00 | 7600 | 0000 | 6D4E | CBE0 | 8A18 | 0907 | 2A00 | 0x2A098ACB |
| [G] NTSC-J | 815E | 5A00 | 7600 | 0000 | 6D4E | B800 | 1E00 | F003 | 2100 | |
| [G] PAL-BDGHI | 8161 | 5A00 | 7600 | 0000 | 6D5F | CBE0 | 8A00 | 0905 | 2A00 | |

(Entries 5 and 6 follow at 0x8170 and 0x8179; no caller uses them.) [G] names the SC_FREQ
bytes but does not define them. Read as a 32-bit phase step of a 27 MHz clock ([G] p.527: "27MHz
clock input only"), 0x21F07C1F × 27 MHz / 2³² = 3.579545 MHz, the NTSC colour subcarrier, and
0x2A098ACB gives 4.433619 MHz, the PAL subcarrier *(inferred)*. Entry 3 gives 3.579611 MHz.

Callers *(code)*:

- `system_init` (0x0A530F, through 0x0A4AE0): entry 1 *(observed: frame 1 of a menu run)*.
- `hw_config_init` (menu cold start): entry 1 if port D bit 4 = 0, entry 4 if it is 1
  (0x0A1409, 0x0A1414). The emulator reads port D bit 4 as 1, so it takes the PAL entry
  (0x0A1414 hit in frame 1) *(observed)*. Which level a real unit has is not known.
- The game banks contain the same routines, but in the `-t` traces of Big Shot Checker
  (`-c 64`) and Ice Hockey (`-c 29`) only 0x703C was accessed *(observed)*.

### AV-out sense: port C bit 12

`av_out_poll` (0x0A3868) runs every 4 frames while 0x215D bit 0 is set. It makes port C
bit 12 an input and reads it. Low → 0x703C bit 0 = 1 (TV on); high → bit 0 = 0 *(code)*. The two
empty functions it calls around the switch (0x082816, 0x08281D) do nothing, so the LCD stays
on. `power_off` (0x0A3BA2) and `boot_relaunch` (0x0A6536) turn TVEN off first.

*(observed)* With `-i C:0x1000:100:300` (bit 12 held low from frame 100) the menu sets
0x703C from 0x001E to 0x001F in frame 103 (`MYAC_BREAK_PC=0x0A4970`). Without it the bit is
never set. Bank 1 and bank 3 games also read and clear 0x703C (bank 1 0x0C8B5E, bank 3
0x0B557A).

The unit has an "AV OUT" jack for a 2.5 mm to AV cable ([M]). So port C bit 12 is most likely
the jack's plug-detect switch, low when a cable is in *(inferred)*.

### TFT show window: 0x706C–0x706F

[H] l.159–162 name 0x706C–0x706F `P_TFT_V_Show_Start`, `P_TFT_V_Show_End`,
`P_TFT_H_Show_Start` and `P_TFT_H_Show_End`. [G] has TFT1_VS_START, VS_END, HS_START and
HS_END at byte offsets 0x1B0–0x1BC, which the /4 rule also puts at 0x706C–0x706F. [G] p.463–464:
"Show Window Register for Vertical/Horizontal Show Start/End Address", default 0 = disabled
*(vendor doc)*.

`lcd_panel_init` (0x04FE4B) walks the configuration record from the serial device
([Serial bus on port B](#serial-bus-on-port-b)) and switches on each tag through the table at
0xF2BB *(code)*:

| Tag | Action | [H] name |
|-----|--------|----------|
| 0x00, 0x01 | LCD command (`lcd_write_cmd2`, `lcd_write_cmd3`) | |
| 0x03 | delay (`delay_100`) | |
| 0x07 | value kept in a local | |
| 0x10, 0x11, 0x12 | 0x7051, 0x7052, 0x7053 | V_Width, VSync_Setup, V_Start |
| 0x13, 0x14 | 0x706C, 0x706D | V_Show_Start, V_Show_End |
| 0x15, 0x16, 0x17 | 0x7055, 0x7056, 0x7057 | H_Width, HSync_Setup, H_Start |
| 0x18, 0x19 | 0x706E, 0x706F | H_Show_Start, H_Show_End |
| 0x1A, 0x1B, 0x1C | 0x7054, 0x7058, 0x7059 | V_End, H_End, RGB_Ctrl |
| 0x20, 0x21 | 0x705B, 0x7050 | MemMode_WCmd, TFT_Ctrl |
| 0x43 | end | |
| others up to 0x42 | skipped | |

The code groups 0x706C/0x706D with the vertical registers and 0x706E/0x706F with the
horizontal ones, which fits the [H] names. No emulator run reaches these writes: they need a
record with these tags, and none is known.

### 0x70B0: still unknown

`text_layer_init` clears bit 0 (bank 0 0x06D8EC, bank 1 0x082CD0) *(code, observed: reads
0x0000)*. [H] has no register there. The /4 rule gives [G]'s P_CSI1_TG2_CTRL1 (a camera-sensor
register), which does not fit a TEXT-layer routine; the nearby 16-bit registers 0x70B4–0x70B9
do not follow /4 either. UNKNOWN.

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
return, or one frame later if the loop overran *(code)*. In the emulator these games use 1–7 %
of each frame outside the wait loop with the vendor cycle counts, and at most about 60 % even if
every instruction fetch paid the full flash wait, so none of them overruns *(observed, see
[Timing](#timing))*.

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
  two frames on hardware. With the vendor cycle counts a pass takes 6.6 % of a frame (at most 8 %),
  and 52 % (at most 61 %) even with no instruction cache at all ([Timing](#timing)), so a pass
  fits in one frame either way and the fast clock comes from the game code *(inferred from the
  documented timing; not measured on hardware)*.

## Timing

How fast the CPU runs and how the frame is laid out, as far as GeneralPlus documents give it.
The emulator follows this (`src/cpu.c` "Cycle counts", `src/soc.c` timing constants and
`bus_wait`). Markers as in the section above; *(vendor)* sources:

| Tag | Document | Public copy |
|---|---|---|
| [G] | *unSP Programmer's Guide* V1.0, 26 Nov 2007 | <https://github.com/GMMan/punitapichan-notes/blob/master/docs/arch/unSP%20Programmer's%20Guide.pdf> |
| [P2] | *GPL162002A/162003A Programming Guide* V1.0, 20 Dec 2006: a same-family 16-bit part whose system registers sit at the addresses this ROM writes | <https://github.com/GMMan/punitapichan-notes/blob/master/docs/other_guides/7164807.pdf> (also <https://manualzz.com/doc/7164807/gpl162002a-162003a-programming-guide>) |
| [P4] | *GPL162004A* datasheet, the sibling part with a μ'nSP 2.0 | <https://github.com/ctxis/Furby/blob/master/datasheets/GPL162004A.pdf> |
| [P32] | *GPL32900A Programming Guide* V0.1, 21 Dec 2010 (PPU chapters; the [G] of docs/ppu.md) | <https://github.com/GMMan/punitapichan-notes/blob/master/docs/other_guides/GPL32900AV01_pro.pdf> |
| [H] | `GPL951_Body.h` register header | <https://github.com/GMMan/punitapichan-notes/blob/master/docs/GPL951_Body.h> |

The public copies of [G], [P2], [P32] and [H] are byte-identical to the local copies the project
used (checked 2026-12-15).

### CPU clock: 96 MHz

- The start-up code at 0x00F80E–0x00F813 (every bank) writes P_PLLN 0x7817 = 0x0020 and
  P_Clock_Ctrl 0x7807 = 0x8418 *(code)*.
- [P2] p.15–18: the fast PLL gives PLLN × 3 MHz, and 0x20 is listed as 96 MHz. 0x8418 sets FAST
  (bit 15, PLL on), C32KOFF (bit 10), DAPLLEN (bit 4) and CLK96M (bit 3, "current clock is 96 MHz";
  the guide says it must be set when the system clock is 96 MHz), with CLKDIV = 0 (SYSCLK = clock
  source) *(vendor)*. [P2] p.11 gives 96 MHz as the CPU's maximum.
- So the CPU runs at 96 MHz, 1,600,000 cycles per 1/60 s frame. The emulator's `CPU_HZ` was
  already 96 MHz; only how cycles are counted changed.

### Instruction cycles

- Per-instruction counts for ISA 2.0 come from [G] Table 6.3 (p.170–173), plus 2 cycles whenever
  an instruction writes PC (note p), wait states ([G] Appendix D, p.189–191) and pipeline stalls
  ([G] §6.3, p.174–178). The full table, the stall rules and the ASSUMPTIONs are in
  [unsp-isa.md §12](unsp-isa.md#12-cycle-counts-isa-20).
- Interrupt entry: 4 cycles, 5 when FR is pushed ([G] p.56–59). No interrupt is taken directly
  after an `[A16]` instruction or a `RETI` ([G] p.180).

### Memory wait states

- The start-up code writes P_MCS0_Ctrl 0x7820 = 0x7F8B and P_MCS1–4_Ctrl 0x7821–0x7824 = 0x0047
  *(code)*. In [P2] p.29–31, 0x7F8B is CS0SIZE 0x7F (128 pages of 64K words), CS0MD = 10 (NOR
  flash), WARWAT = 0 and CS0WAIT = 11, and an access takes (CS0WAIT + 1) = 12 SYSCLK cycles. The
  reset value is 0x003F (CS0WAIT 15) *(vendor)*.
- The emulator charges a flash access (CPU address 0x8000 and up) CS0WAIT = 11 cycles on top of
  the instruction's base count, which already holds one cycle for the access (ASSUMPTION: the
  guide gives the total, not how it splits). It reads CS0WAIT from 0x7820, so the boot code runs
  with 15 until it lowers it. Internal RAM 0x0000–0x6FFF and the registers 0x7000–0x7FFF add no
  wait (ASSUMPTION: no document gives their timing; they are on-chip).
- WARWAT (write-after-read wait) is 0 in every value the ROM writes, so it is not modelled.

### Instruction cache

- The start-up code writes P_Cache_Ctrl 0x7819 = 0x0002, waits for bit 1 to clear, then writes
  0x001D and 0x0011 and waits for bit 0 *(code)*. In [H] bit 0 enables the cache, bit 1 clears it,
  bits 2–3 select a size and bit 4 enables burst fills. [P4] gives the sibling part a 4 KB
  (2K × 16) I-cache *(vendor)*. No document found gives the line length, the mapping or the cost
  of a miss.
- The emulator: with 0x7819 bit 0 set every instruction fetch is free (ASSUMPTION: every fetch
  hits); with it clear a fetch from flash pays the flash wait. Real misses fall between these two
  cases, so the measurements below give both as bounds.

### Frame and line timing

- [P32] §13.1: QVGA 320×240 runs at 60 fps on NTSC (50 on PAL); §13.7: the NTSC line counter
  runs 0–262, i.e. 263 lines per frame *(vendor)*. The ROM never writes the TFT timing registers
  0x7050–0x706F *(observed: `-t`, menu and games)*, so the emulator keeps the NTSC QVGA layout:
  263 lines of 96,000,000 / (60 × 263) ≈ 6,083.7 cycles, visible lines 0–239, vblank (and the
  IRQ5 vblank flag) from line 240. ASSUMPTION: the panel is driven with this timing; a TFT could
  have its own, and the exact NTSC rate (59.94 Hz) is not in the documents, so a frame is taken as
  exactly 1/60 s.
- The CPU runs to an absolute cycle target at the end of each line, so a frame is exactly
  1,600,000 cycles on average and an instruction that runs past a line's end is paid back on the
  next line (before 2026-12-15 each line restarted its budget and the overrun was lost, which
  made frames about 0.03 % longer).

### Measured CPU load

Method *(observed)*: a scratch harness built from `src/` runs each program (menu, or `-c N` as
the menu would launch it, with A pressed for 4 frames every 90 and Right held at times), and
counts as idle every cycle spent in a short loop that repeats exactly and writes no memory (the
`wait_frames` poll). Load = the rest, per frame, frames 300–899. "Before" is the 2 + length model,
"after" the vendor model with an ideal cache, "no cache" the same with every fetch from flash
paying 11 wait cycles.

| Program | Before: mean / max | After: mean / max | No cache: mean / max | Frames > 99 % (before / after / no cache) |
|---|---|---|---|---|
| Menu (title) | 0.6 / 2.2 % | 0.4 / 1.6 % | 2.6 / 10 % | 0 / 0 / 0 |
| 20 Fencing | 5.5 / 29 % | 3.3 / 14 % | 23 / 100 % | 0 / 0 / 43 |
| 23 Run | 4.3 / 7.5 % | 2.6 / 4.5 % | 20 / 34 % | 0 / 0 / 0 |
| 24 Swim | 11.2 / 13.2 % | 6.6 / 7.9 % | 52 / 61 % | 0 / 0 / 0 |
| 25 Racing | 8.8 / 11.5 % | 5.5 / 8.5 % | 41 / 65 % | 0 / 0 / 0 |
| 28 Basketball | 1.5 / 4.1 % | 0.9 / 2.7 % | 7.0 / 16 % | 0 / 0 / 0 |
| 29 Ice Hockey | 3.0 / 4.1 % | 1.8 / 2.4 % | 14 / 19 % | 0 / 0 / 0 |
| 35 Gobang | 6.6 / 100 % | 6.1 / 100 % | 20 / 100 % | 22 / 17 / 97 |
| 61 West Cowboy | 1.2 / 4.0 % | 0.7 / 2.5 % | 5.5 / 17 % | 0 / 0 / 0 |
| 73 Castle Smasher | 5.5 / 8.5 % | 3.3 / 5.1 % | 26 / 38 % | 0 / 0 / 0 |
| 90 Shape Switcher | 9.8 / 12 % | 6.1 / 9.7 % | 46 / 89 % | 0 / 0 / 0 |
| 96 On Fire | 3.1 / 63 % | 1.9 / 35 % | 14 / 100 % | 0 / 0 / 3 |
| 215 Cake Party | 11.5 / 81 % | 6.7 / 47 % | 53 / 100 % | 0 / 0 / 26 |
| 243 Pool Party | 3.2 / 5.7 % | 1.9 / 3.4 % | 15 / 27 % | 0 / 0 / 0 |
| 252 Crazy Moto | 10.3 / 14 % | 6.5 / 9.3 % | 49 / 78 % | 0 / 0 / 0 |
| 256 Mini Fighter | 4.5 / 10 % | 2.7 / 8.1 % | 21 / 49 % | 0 / 0 / 0 |
| 292 City Battle | 2.6 / 7.9 % | 1.6 / 4.9 % | 12 / 28 % | 0 / 0 / 0 |
| 424 Button Jumper | 5.1 / 9.5 % | 3.1 / 6.7 % | 24 / 44 % | 0 / 0 / 0 |
| 442 Color Stone Loops | 1.9 / 9.3 % | 1.1 / 7.3 % | 8.2 / 44 % | 0 / 0 / 0 |
| 461 What Goes Together | 2.2 / 100 % | 1.3 / 73 % | 10 / 100 % | 2 / 0 / 10 |
| 474 Find the Most Heavy | 2.7 / 100 % | 1.6 / 73 % | 12 / 100 % | 3 / 0 / 13 |

- Busy code averages about 2.0 cycles per instruction with the vendor counts (3.3 before; the
  vendor's own "average CPI 2" for ISA 2.0, [G] p.181) and about 15 with no cache. The emulator now
  runs about 575,000 instructions per frame instead of 400,000.
- **No game's per-frame work stops fitting in a frame** with the vendor counts: the highest
  per-frame peak of the 20 is 73 % (a one-frame screen change in 461 and 474, which overran one to
  three frames before). Gobang's computer move is the exception in every model: its board rating
  (`gobang_evaluate_board` 0x058334) runs 1–1.5 frames for each move, 17 overrun frames in 600
  here (22 before), as short bursts right after a press; the wiki's "no visible thinking delay"
  still holds. With no cache the move would take about six frames, and Fencing, Cake Party and On
  Fire would drop frames.
- So the uneven game clocks in [Game clocks](#game-clocks) do not come from CPU load in any of
  these timing models: the documented timing leaves every game loop well inside its frame.

