# Memory map

Addresses are 22-bit CPU word addresses. RAM addresses are for the bank-0 menu unless a
section says otherwise; the game banks share most of the same "shell" code and layout (see
[Game banks](#game-banks)).

Status of each entry:

- *confirmed*: seen in the in-house emulator (memory watch, RAM dump or I/O trace).
- `code 0xADDR`: read from the disassembly; the address is the routine (bank 0 unless stated).
- *(vendor doc)*: name and meaning from a GeneralPlus document for a sibling chip, matched by
  address and by the values the ROM writes (sources and pages in
  [hardware.md](hardware.md#sources)). No GPL16250 document is known.
- INFERRED: a reasoned guess; not checked.
- UNKNOWN: the ROM uses it, but its meaning is not known.

## 1. CPU address map

| Range | Contents | Status |
|-------|----------|--------|
| 0x000000–0x002FFF | RAM used by the ROM: variables and buffers (section 3), stack top 0x2FFF | code 0x00F800 (start-up sets SP = 0x2FFF) |
| 0x003000–0x006FFF | Treated as RAM by the emulator. Never written in any run (stays zero). The only code found that writes here is the exit of the unused controller-grip screen (0x0A3E15, bank 0), which sets bits in 0x3D01/0x3D03/0x3D04 for catalog numbers 200–293; nothing reaches it | INFERRED: unused |
| 0x007000–0x007FFF | I/O registers and PPU/SPU RAMs (section 2) | code |
| 0x008000–0x01FFFF | Boot window: flash words 0x8000–0x1FFFF of the current bank. Holds the init-data table (0x8000), the IRQ handlers (0x800B, 0x80C6), start-up code (0xF800) and the vectors (0xFFF5–0xFFFF) | *confirmed* (all banks boot) |
| 0x020000–0x3FFFFF | Chip-select space: flash word (addr − 0x20000) of the current 16 MiB bank. Program code and data run from here | *confirmed* |

- **Vectors** (raw words, all banks): 0xFFF5 BREAK, 0xFFF6 FIQ, 0xFFF8–0xFFFB IRQ0–3,
  0xFFFE–0xFFFF IRQ6–7 all point to 0xF869 (a plain return); 0xFFF7 RESET → 0xF800;
  IRQ4 (SPU beat) → 0x80C6 and IRQ5 (frame) → 0x800B. Bank 3 differs: IRQ4 → 0x8295,
  IRQ5 → 0x81DA.
- **Flash banks.** The 128 MiB flash holds eight 16 MiB images. Port D bits 15, 1 and 2 select
  the bank ([hardware.md](hardware.md#port-d-flash-bank-select)); the launcher is in
  [menu.md](menu.md#launch-sequence). The emulator's mapping is in [src/soc.h](../src/soc.h)
  and `src/soc.c`.
- **Above 22 bits.** A bank holds 8 M words, but the CPU sees only flash words up to 0x3DFFFF
  directly. The DMA engine, PPU and SPU take wider addresses (the emulator maps them the same
  way, past 0x3FFFFF; see `do_dma` and `soc_ppu_read` in `src/soc.c`).
- **0x7810 page register** (P_BankSwitch). For a segment ≥ 0x20 the code writes
  0x7810 = seg >> 5, sets DS = 0x20 | (seg & 0x1F), and restores 0x7810 afterwards; the old
  value is kept in RAM 0x1FE2 (code 0x08539F, 0x085235). *(vendor doc)* On the sibling
  GPL162002A, bank n maps physical words n × 0x200000 … +0x1FFFFF onto CPU 0x200000–0x3FFFFF,
  default 1 (identity), which is exactly what this code assumes
  ([hardware.md](hardware.md#memory-controller-0x78200x7841)). The emulator ignores it. In the
  runs checked the code never selected another bank. See [spu.md §2.6](spu.md).
- **Start-up** (code 0x00F800): sets SP, sets the memory timing (0x782D), starts the PLL at
  96 MHz (0x7817, 0x7807, polls 0x780F), sets the flash chip select (0x7820–0x7824) and turns on
  the instruction cache (0x7819); see section 2 and
  [hardware.md](hardware.md#clock-start-up). Then it copies the init-data table at 0x8000 to RAM and
  calls `main`. Bank 0 has one entry: 0x143 words to 0x2044–0x2186. Bank 1 copies 0x158 words
  and bank 3 0x142 words, both to 0x2044.

## 2. I/O registers used by the ROM (0x7000–0x7FFF)

Vendor names are given only where another doc in `docs/` gives them. The tags [G] (GPL32900A
guide) and [H] (GPL951 header) are those of [ppu.md](ppu.md); the system-control names
(0x7807–0x7841) come from the GPL162002A guide and the GPL162004A/162005A code reference
([hardware.md "Sources"](hardware.md#sources)). "Trace" means the
register showed up in the emulator's I/O trace (menu and eight games).

| Address | Name | Use in this ROM | Doc | Status |
|---------|------|-----------------|-----|--------|
| 0x7010–0x7015 | P_Tx1_X_Position … P_Tx1_A_PTR | TEXT1 scroll, attribute, control, number/attribute array pointers (0x7014 = 0x0000, 0x7015 = 0x0C00) | [ppu.md §1](ppu.md) | *confirmed* (trace) |
| 0x7016–0x701B | P_Tx2_* | TEXT2, same layout (0x701A = 0x0800, 0x701B = 0x0E00) | [ppu.md §1](ppu.md) | *confirmed* (trace) |
| 0x7020–0x7022 | P_Segment_Tx1/Tx2/Sp | Character data segments, low halves | [ppu.md §3.3](ppu.md) | *confirmed* (trace) |
| 0x702A | P_Blending | Blend level | [ppu.md §7.1](ppu.md) | *confirmed* (trace) |
| 0x702B–0x702D | — | Segment high halves | [ppu.md §0](ppu.md) | *confirmed* (trace) |
| 0x703C | P_TV1_CTRL ([G] /4) | TV encoder control. `tv_set_mode` (0x0A489F) writes 0, then 0x001F (TV on, user-defined standard, non-interlaced QVGA); `av_out_poll` (0x0A3868) sets bit 0 (TVEN) while port C bit 12 is low | [hardware.md](hardware.md#tv-encoder-0x703c-and-0x70800x7088) | *(vendor doc)*, *confirmed* (trace; bit 12 held low → 0x001F) |
| 0x7042 | P_Sp_Control | Sprite control | [ppu.md §5.4](ppu.md) | *confirmed* (trace) |
| 0x7050–0x7059, 0x705B | P_TFT_Base = 0x7050 | LCD controller set-up (code 0x04FE4B) and command/data pairs 0x705B, 0x7050 (code 0x08291F). Not reached in emulator runs | [ppu.md §8](ppu.md) | code |
| 0x7062, 0x7063 | P_PPU_IRQ_Control/Status | PPU IRQ enable; frame handler acks 0x7063 (code 0x00800B) | [ppu.md §7.3](ppu.md) | *confirmed* (trace) |
| 0x706C–0x706F | P_TFT_V_Show_Start, V_Show_End, H_Show_Start, H_Show_End ([H]; [G] TFT1_VS/HS_START/END) | TFT show window, 0 = off. Set by config-record tags 0x13, 0x14, 0x18, 0x19 in `lcd_panel_init` (code 0x04FF1F). Not reached in emulator runs | [hardware.md](hardware.md#tft-show-window-0x706c0x706f) | *(vendor doc)*, code |
| 0x7070–0x7072 | P_SPDMA_* | Sprite DMA from the RAM buffers (code 0x00800B) | [ppu.md §5.5](ppu.md) | *confirmed* (trace) |
| 0x707E | P_PPU_RAM_Bank | 1 then 0 around the two sprite DMAs (code 0x00800B) | [ppu.md §7.5](ppu.md) | *confirmed* (trace) |
| 0x707F | P_PPU_Enable | PPU enable; bit 6 tested (code 0x0A5256) | [ppu.md §7.4](ppu.md) | *confirmed* (trace) |
| 0x7080–0x7088 | P_TV1_SATURATION … P_TV1_VIDEODAC ([G] /4) | TV encoder settings: nine words from the table at 0x8143 (NTSC entry 1 or PAL entry 4 by port D bit 4). Values match [G]'s recommended ones; the subcarrier bytes give 3.579545 / 4.433619 MHz. [H]'s STN names for 0x7080–0x7086 do not fit | [hardware.md](hardware.md#tv-encoder-0x703c-and-0x70800x7088) | *(vendor doc)*, *confirmed* (trace, menu) |
| 0x70B0 | — | Bit 0 cleared by `text_layer_init` (code 0x06D8EC; bank 1 0x082CD0). Not in [H]; /4 gives a camera-sensor register of [G], which does not fit | [hardware.md](hardware.md#0x70b0-still-unknown) | UNKNOWN |
| 0x70B4–0x70B7 | — | High halves of the Tx1/Tx2 N_PTR and A_PTR | [ppu.md §1.4](ppu.md) | *confirmed* (trace) |
| 0x7100–0x71FF | — | Line offset RAM; 0x100 words written | [ppu.md §1.6](ppu.md) | *confirmed* (trace) |
| 0x7300–0x73FF | — | Palette RAM, DMA from 0x204A or 0x1500 | [ppu.md §4](ppu.md) | *confirmed* (trace) |
| 0x7400–0x77FF | — | Sprite RAM (two halves, 0x707E) | [ppu.md §5.1](ppu.md) | *confirmed* (trace) |
| 0x7807 | P_Clock_Ctrl | 0x8418 at start-up (0x00F800) and in the sleep stub (0x0A738C): fast PLL on, CLK96M, DA/AD PLL on, no 32 kHz output, divider 1 | [hardware.md](hardware.md#clock-start-up) | *(vendor doc)*, *confirmed* (trace) |
| 0x7808 | P_LVR_Ctrl | 0x22 in the sleep stub: bit 1 turns the low-voltage reset off; bit 5 UNKNOWN | [hardware.md](hardware.md#power-down-sleep-stub) | *(vendor doc)*, code 0x0A73E4 |
| 0x780E | P_SLEEP | 0xA00A in the sleep stub: all clocks stop; wake-up resets the system | [hardware.md](hardware.md#power-down-sleep-stub) | *(vendor doc)*, code 0x0A738C |
| 0x780F | P_Power_State | Bits 2:0 = power state; start-up waits for ≠ 0 (not "clock change"), then for 2 (fast PLL). Read 0x0002 in the emulator | [hardware.md](hardware.md#clock-start-up) | *(vendor doc)*, *confirmed* (trace) |
| 0x7810 | P_BankSwitch | Bank n shows physical words n × 0x200000 at CPU 0x200000–0x3FFFFF; default 1 (section 1) | [hardware.md](hardware.md#memory-controller-0x78200x7841), [spu.md §2.6](spu.md) | *(vendor doc)*, code 0x08539F |
| 0x7817 | P_PLLN | PLL = value × 3 MHz: 0x20 = 96 MHz at start-up, 0x10 = 48 MHz in the sleep stub | [hardware.md](hardware.md#clock-start-up) | *(vendor doc)*, *confirmed* (trace) |
| 0x7819 | P_Cache_Ctrl | Instruction cache: start-up clears it (2, waits for bit 1 = 0), writes 0x1D then 0x11 (burst, enable), waits for bit 0 | [hardware.md](hardware.md#instruction-cache-0x7819) | *(vendor doc)* (GPL951 header only), *confirmed* (trace) |
| 0x7820–0x7824 | P_MCS0_Ctrl … P_MCS4_Ctrl | Chip-select size, device type and wait states. 0x7820 = 0x7F8B: 8 M words (one 16 MiB bank), NOR flash, 12 SYSCLK per access. 0x7821–0x7824 = 0x0047. The test-mode checksum sets 0x7820 = 0xFF8D (16 M words, 14 cycles) before reading flash (0x00ECE3) | [hardware.md](hardware.md#memory-controller-0x78200x7841) | *(vendor doc)*, *confirmed* (trace) |
| 0x782D | P_RAW_WAR | "Write/Read Timing". Start-up sets bits 3:0 to 5; bit layout UNKNOWN | [hardware.md](hardware.md#register-summary) | *(vendor doc)* (name only), code 0x00F803 |
| 0x7840 | P_Mem_Ctrl | Memory pin enables (MCS0–MCS4, RD, WE). Launch stub keeps only bit 0 (MCS0), freeing the chip-select pins on port D | [hardware.md](hardware.md#memory-controller-0x78200x7841), [menu.md](menu.md#launch-sequence) | *(vendor doc)*, code 0x0A76C2 |
| 0x7841 | P_Addr_Ctrl | Address-pin enables. 0x01FF (power-on value) means cold boot (code 0x0A6543); the launch stub clears bit 8, INFERRED: the pin shared with port D bit 15 (bank bit 0) | [hardware.md](hardware.md#memory-controller-0x78200x7841), [menu.md](menu.md#launch-sequence) | *(vendor doc)* name, code (the emulator assumes 0x01FF at power-on) |
| 0x7860–0x7863 | port A | Only in the serial-bus pin table (code 0x08E0C0); not accessed | [hardware.md](hardware.md#gpio) | code |
| 0x7868–0x786B | port B | Battery and power sense; serial-bus lines (bits 5, 6) | [hardware.md](hardware.md#port-b-power-and-battery-sense) | *confirmed* (trace) |
| 0x786C | — | Read and written back by `sbus_set_line` (code 0x08DFC0): the serial-bus driver keeps its line masks as 32-bit values and writes the high half (0) to the register after port B's attribute register. No other use | [hardware.md](hardware.md#serial-bus-on-port-b) | code, *observed* |
| 0x7870, 0x7872, 0x7873 | port C | Buttons | [hardware.md](hardware.md#port-c-buttons-active-low) | *confirmed* (trace) |
| 0x7878, 0x787A, 0x787B | port D | Bank select (launch stub) | [hardware.md](hardware.md#port-d-flash-bank-select) | *confirmed* |
| 0x7880–0x7883 | port E | Only in the serial-bus pin table; not accessed | — | code 0x08E0C0 |
| 0x78F0 | P_Audio_Ctrl_Base | 0xB000 written once (code 0x0A532D) | [spu.md §1](spu.md) | *confirmed* (trace) |
| 0x7A80 | — | DMA control: 0x0200, then 0x0009 to start | — | *confirmed* (trace; emulator `do_dma`) |
| 0x7A81–0x7A83 | — | DMA source, destination, length (low halves) | — | *confirmed* (trace) |
| 0x7A84–0x7A86 | — | DMA source, destination, length high halves | — | *confirmed* (trace) |
| 0x7ABF | — | DMA status: polled for bit 0, written 1 to clear | — | *confirmed* (trace) |
| 0x7B80–0x7BBD | P_SPU_Ctr* | SPU global registers | [spu.md §3](spu.md) | *confirmed* (trace) |
| 0x7C00–0x7FFF | P_SPU_Ch* | SPU attribute and phase RAM | [spu.md §2.3–2.4](spu.md) | *confirmed* (trace) |

## 3. RAM map (bank-0 menu and shared shell)

Overall layout (bank 0):

| Range | Use |
|-------|-----|
| 0x0000–0x0FFF | TEXT layer arrays; also scratch for the config read, the hand-off block and RAM-run code |
| 0x1000–0x15FF | Sprite and palette buffers |
| 0x1600–0x1DFF | Per-game work RAM |
| 0x1E00–0x1FE5 | SPU driver |
| 0x1FE6–0x2043 | Shell variables, not initialised by start-up |
| 0x2044–0x2186 | Shell variables with initial values (copied by start-up) |
| 0x2187–0x2FFF | Free; stack grows down from 0x2FFF |

### 3.1 0x0000–0x0FFF: TEXT arrays and hand-off

`ppu_init` (0x0A5154) clears 0x0000–0x0FFF (*confirmed*: the watch on 0x0412 saw the clear at
0x0A56D6), so everything below is short-lived.

| Address | Size | Name | Meaning | Evidence | Status |
|---------|------|------|---------|----------|--------|
| 0x0000 | 0x800 | TEXT1 number array | Pointer set by `text_set_ptrs(0, 0x800, 0xC00, 0xE00)`. Size is the gap to the next array | 0x7014 = 0 in trace, 0x1FE6 | *confirmed* |
| 0x0800 | 0x400 | TEXT2 number array | as above | 0x701A = 0x0800 | *confirmed* |
| 0x0C00 | 0x200 | TEXT1 attribute array | as above | 0x7015 = 0x0C00 | *confirmed* |
| 0x0E00 | 0x200 | TEXT2 attribute array | as above | 0x701B = 0x0E00 | *confirmed* |
| 0x0000 | ? | config buffer | `sbus_read_block(0)` (0x08EBF8) reads the serial device here; `config_read` (0x04FD25) parses it (section 3.6) | code 0x04FD25 | code |
| 0x0400–0x0403 | 4 | hand-off signature | 'C' 'H' 'I' 'P'; checked by 0x0A65E8. Without it a game relaunches the menu | menu.md | *confirmed* |
| 0x0410 | 1 | hand-off frame count | copy of 0x2044; read back into 0x2044 on boot | code 0x07FE16, 0x07FD69 | code |
| 0x0411 | 1 | hand-off frame sync | copy of 0x2045 | code 0x07FE16, 0x07FD69 | code |
| 0x0412 | 1 | hand-off catalog | copy of 0x214F (catalog to run). Watch: 0x006E written at 0x07FE38, then program 1 started | 0x07FE16 | *confirmed* |
| 0x0413 | 1 | hand-off previous screen | copy of 0x2151 | code 0x07FE16, 0x07FD69 | code |
| 0x0414–0x0415, 0x0417–0x041A | 6 | — | not written by the menu | code 0x07FE16 | code |
| 0x0416 | 1 | hand-off return screen | copy of 0x215B | code 0x07FE16, 0x07FD69 | code |
| 0x041B | 1 | hand-off system flags | copy of 0x215D | code 0x07FE16, 0x07FD69 | code |
| 0x041C | 1 | hand-off music volume | from `sound_get_volume` (0x214A); restored on boot only if 0x215D bit 2 is set | code 0x07FE16, 0x07FD69 | code |
| 0x0500–0x057F | 0x80 | launch stub | copied from 0x0A76C2 and run; sets port D and jumps through 0xFFF7 | code 0x0A76EF | *confirmed* (launches work) |
| 0x0600 | 1 | bank bits | port D value `((id & 0x10) << 11) \| ((id & 0x60) >> 4)` | code 0x0A76EF | code |
| 0x0601 | 1 | — | written 0 by the launcher | code 0x0A76EF | UNKNOWN |
| 0x0602 | 1 | program ID to start | copy of 0x215C; the new bank reads it into 0x215C (0x0A6543) | emulator log | *confirmed* |
| 0x0400–0x06FF | 0x300 | sleep stub | copied from 0x0A738C and run by `power_off` (0x0A3AFB) | code 0x0A73FE | code |
| 0x0400–0x05FF, 0x0602–0x0607 | — | test-mode checksum | code copied from 0x00ECE1 / 0x00EDC1; 0x0602 return program, 0x0603 bank to check, 0x0604 sum, 0x0605 word at 0xFFFE, 0x0606/0x0607 segment range | code 0x00ED92, 0x00EE4F | code |

### 3.2 0x1000–0x1DFF: buffers and game RAM

| Address | Size | Name | Meaning | Evidence | Status |
|---------|------|------|---------|----------|--------|
| 0x1000 | 0x400 | sprite buffer, half 0 | DMA to 0x7400 with 0x707E = 0 (pointer in 0x1FEA) | code 0x00800B; pointer *confirmed* | *confirmed* |
| 0x1400 | 0x100 | sprite buffer, half 1 | DMA to 0x7400 with 0x707E = 1 (pointer in 0x1FEB) | code 0x00800B, clear 0x08956E | *confirmed* |
| 0x1500 | 0x100 | palette buffer | DMA to 0x7300 when 0x1FEF is set (pointer in 0x1FEC) | code 0x00800B | *confirmed* |
| 0x1600 | 0x800 | game work RAM | cleared by `clear_ram_1600` (0x0A56E0) at start-up; each game lays it out itself | code 0x0A56E0 | code |
| 0x1600 | 1 | game state or counter | game-specific: state 0–3 in Find Fault (0x0A134B); frame counter in Gobang (0x056933) and Blackjack (0x0A4DD1) | code | code |
| 0x1601 | 1 | game state | Darts switches on it (0x0A6386); other games use other cells (Tennis 0x1777, Golf 0x1689, Move Box 0x17BF) | code | code |

### 3.3 0x1E00–0x1FE5: SPU driver

`spu_driver_vars_init` (0x084556) sets 0x1E00–0x1FD8 and 0x1FE5. Values marked *confirmed*
come from a menu RAM dump during music.

| Address | Size | Name | Meaning | Evidence | Status |
|---------|------|------|---------|----------|--------|
| 0x1E00 | 1 | music mask ch16–31 | channels the song may use (init 0xFFFF; seen 0x0000) | code 0x084556, 0x08519D | *confirmed* |
| 0x1E01 | 1 | note-off mask ch16–31 | ORed into 0x7BAA, then cleared | code 0x085168 | code |
| 0x1E02 | 1 | music mask ch0–15 | as 0x1E00 (seen 0xFFC0 = 10 channels, matching 0x1FE4) | code 0x084556 | *confirmed* |
| 0x1E03–0x1E52 | 5 × 16 | per-track arrays | at 0x1E03, 0x1E13, 0x1E23, 0x1E33, 0x1E43 | code 0x084556 | INFERRED (per-track) |
| 0x1E63 | 32 | per-channel, init 0x40 | INFERRED: pan | code 0x084556 | INFERRED |
| 0x1E83 | 32 | per-channel, init 0x7F | INFERRED: channel volume | code 0x084556 | INFERRED |
| 0x1EA3 | 1 | note-off mask ch0–15 | ORed into 0x7B8A, then cleared | code 0x085168 | code |
| 0x1EA4 | 1 | channel count | 0x20 | code 0x084556 | *confirmed* |
| 0x1EA5 | 33 | note timers | counted down per beat | code 0x0851FF | code |
| 0x1EC8 | 16 | track → channel map | | code 0x084556 | INFERRED |
| 0x1ED8 | 32 | channel → track map | 0xFFFF = free; set 0xFFFF on note-off | code 0x085168 | code |
| 0x1EF8 | 1 | music status | bit 0 playing (0x08491F), bit 9 loop (0x084929), bit 10 paused (0x084A03); seen 0x0201 | code | *confirmed* |
| 0x1EF9–0x1EFA | 2 | song start | segment, offset | code 0x08491A | *confirmed* |
| 0x1EFB–0x1EFC | 2 | song read pointer | segment, offset | code 0x08491A | *confirmed* |
| 0x1F07 | 1 | shortest note time | result of `spu_min_note_time` | code 0x0851FD | code |
| 0x1F08–0x1F1B | 0x14 | sample header | copy of a sample's 20-word header | code 0x08539F | code |
| 0x1F1C–0x1F1D | 2 | header address | far address of that header | code 0x08539F | code |
| 0x1F1E–0x1F22 | 5 | note-on temps | 0x1F21 = ChPan word (`spu_calc_panvol` 0x085338) | code 0x084B1A | code |
| 0x1F23 | 1 | music volume | `spu_set_volume` (0x085395) stores v & 0x7F; init 0x7F, seen 0x3F | code | *confirmed* |
| 0x1F24 | 1 | current tempo | `spu_set_beat_base` (0x0853F2); seen 0x8C | code | *confirmed* |
| 0x1F25–0x1FD5 | — | channel tables | 0x1F25[16], 0x1F35[32], 0x1F55, 0x1F56[64], 0x1F96[64] | code 0x084556 | UNKNOWN |
| 0x1FD6 | 1 | — | 0xFFFF from `spu_init` (0x085235); used by beat handler and music stop | code | UNKNOWN |
| 0x1FD7 | 1 | reference tempo | `spu_set_tempo` (0x085402); seen 0x8C | code | *confirmed* |
| 0x1FD8 | 1 | end of song | 0xFFFF set at 0x0847F1; beat IRQ (0x084653) then stops the music channels and clears it | code | code |
| 0x1FD9–0x1FDD | 5 | note-on temps | `spu_start_note` | code 0x084B1A | code |
| 0x1FDE–0x1FE1 | 4 | multiply temps | `spu_mul16x16` | code 0x084500 | code |
| 0x1FE2 | 1 | saved 0x7810 | restored after far reads | code 0x08539F | code |
| 0x1FE4 | 1 | music channel count | set by `spu_set_music_channel_mask` with 0x1E00/0x1E02; read by `spu_alloc_channel` (0x084F85); seen 0x0A | code 0x0852BC | *confirmed* |
| 0x1FE5 | 1 | sample segment offset | added to sample segments; init 0 | code 0x084556, 0x08539F | code |

### 3.4 0x1FE6–0x2043: shell variables (not initialised by start-up)

| Address | Size | Name | Meaning | Evidence | Status |
|---------|------|------|---------|----------|--------|
| 0x1FE6–0x1FE9 | 4 | TEXT array pointers | 0x0000, 0x0800, 0x0C00, 0x0E00 | `text_set_ptrs`; dump | *confirmed* |
| 0x1FEA | 1 | sprite buffer half 0 | 0x1000 | code 0x00800B; dump | *confirmed* |
| 0x1FEB | 1 | sprite buffer half 1 | 0x1400 | code 0x00800B; dump | *confirmed* |
| 0x1FEC | 1 | palette buffer | 0x1500 | code 0x00800B; dump | *confirmed* |
| 0x1FED | 1 | commit scroll | next frame IRQ copies the scroll shadows | code 0x00800B, main 0x0A15DD | code |
| 0x1FEE | 1 | commit sprites | next frame IRQ DMAs the sprite buffers | code 0x00800B | code |
| 0x1FEF | 1 | commit palette | next frame IRQ DMAs the palette buffer | code 0x00800B | code |
| 0x1FF0 | 1 | commit enable | set by `wait_frames` (0x0A6E50); the frame IRQ acts on 0x1FED–0x1FEF only while set, then clears all four | code 0x00800B | code |
| 0x1FF1–0x1FF2 | 2 | resource base | far address (low, high) of the graphics resource header | code 0x0A5154 | code |
| 0x1FF3–0x1FF4 | 2 | tilemap table | base + header word | code 0x0A5154, 0x06E54A | code |
| 0x1FF5–0x1FF8 | 4 | meta-sprite tables | two far pointers | code 0x0895A5 | code |
| 0x1FF9–0x1FFA | 2 | sprite character data | written to 0x7022 / 0x702D | code 0x0A5154 | code |
| 0x1FFB–0x1FFE | 4 | palette tables | two far pointers | code 0x094FAD, 0x0950A6 | code |
| 0x1FFF–0x2000 | 2 | TEXT1 scroll shadow | copied to 0x7010 / 0x7011 | code 0x00800B | code |
| 0x2001, 0x2004 | 2 | deferred-scroll flags | | code 0x06D31D | code |
| 0x2002–0x2003 | 2 | TEXT2 scroll shadow | copied to 0x7016 / 0x7017 | code 0x00800B | code |
| 0x2005 | 1 | buttons now | port C bits 0–11 (seen 0x0DFE with A and one volume key held) | code 0x0A432D | *confirmed* |
| 0x2006 | 1 | buttons before | previous 0x2005 | code 0x0A432D | code |
| 0x2007–0x201C | 0x16 | sound library headers | 0x2007 music library, 0x200B sound-effect library; 0x2013/0x2014 give 0x7B9F; 0x201C used by note-on | code 0x09E09B, 0x085235 | code |
| 0x201D–0x203A | 30 | key states | 0x201D + key code; 0 idle, 1 released, 2 held, 3 pressed. Codes: 0 Up, 1 Down, 2 Left, 3 Right, 4/6 A, 5/7 B, 8 Left, 9 Right, 0x0C Back, 0x1C and 0x1D volume keys | code 0x0A4499; A held → 0x2021 = 0x2023 = 2 | *confirmed* |
| 0x203B–0x203E | 4 | input variables | cleared by `input_init` (0x0A4269); no other direct use | code | UNKNOWN |
| 0x203F | 1 | battery state | 0 none … 3 red; see [hardware.md](hardware.md#battery-indicator-menu) | code 0x09FF04 | code |
| 0x2040 | 1 | battery decision count | counts decisions that give state 4 (lowest bucket); `menu_draw_battery` tests > 2, but both branches do the same | code 0x09FF04, 0x0A4122 | code |
| 0x2041 | 1 | battery sample counter | decides after 3 samples; seen 1 | code 0x09FF04 | *confirmed* |
| 0x2042 | 1 | battery "voltage" | 0xFD OK, 0xF7 low; seen 0xFD | code 0x09FF04 | *confirmed* |
| 0x2043 | 1 | — | only cleared (`battery_reset` 0x09FE9E) | code | UNKNOWN |

### 3.5 0x2044–0x2186: shell variables with initial values

Start-up copies the initial values from flash (code 0x00F800, table at 0x8000).

| Address | Size | Name | Meaning | Evidence | Status |
|---------|------|------|---------|----------|--------|
| 0x2044 | 1 | frame counter | +1 per frame IRQ; wraps at 60000 (`wait_frames` subtracts 0xEA60 by adding 0x15A0) | code 0x00800B, 0x0A6E50 | *confirmed* |
| 0x2045 | 1 | last synced frame | `wait_frame(s)` wait until 0x2044 − 0x2045 reaches 0x2046 | code 0x0A6DDA, 0x0A6E50 | code |
| 0x2046 | 1 | frames per step | set by `wait_frame` (1) / `wait_frames(n)`; also the step for the idle timer | code 0x0A6E50, 0x0A3829 | code |
| 0x2047–0x2048 | 2 | frame callback | far pointer (offset, segment) called each frame IRQ; seen 0x0A4547 (`menu_frame_callback`) | code 0x00800B | *confirmed* |
| 0x2049 | 1 | commit fade palette | set by `fade_in` / `fade_out`; frame IRQ DMAs 0x204A to 0x7300 and clears it | code 0x0955A5, 0x0956D1, 0x00800B | code |
| 0x204A–0x2149 | 0x100 | fade palette buffer | written by `palette_fade_level` | code 0x094DE9 | code |
| 0x214A | 1 | music volume | `sound_get_volume` / `sound_set_volume` (0x09E4A4 / 0x09E4B0); init 0x7F, set 0x3F by config | code | *confirmed* |
| 0x214B | 1 | sound-effect volume | 0x09E7F6 / 0x09E802; seen 0x3F | code | *confirmed* |
| 0x214C–0x214D | 2 | RNG state | 32-bit; `srand` (0x0A6666) writes seed and 0; `rand(n)` (0x0A6674): state = state × 214013 + 2531011, returns ((state >> 16) & 0x7FFF) mod n. Init 1. Games seed with 0x2044 | code | code |
| 0x214E | 1 | screen frame count | −1 on screen change, +1 per frame while the exit overlay is closed (0x0A44FC), wraps after 30000 to 1; `screen_entered` (0x0A68E6) reads it. Seen 0x03E7 | code | *confirmed* |
| 0x214F | 1 | current screen | catalog number; `main` dispatches on it (table 0x8194). Bank 1 with `-c 64`: 0x0040 | code 0x0A1576 | *confirmed* |
| 0x2150 | 1 | next screen | `exit_to_catalog` (0x0A68F2) moves it to 0x214F | code | code |
| 0x2151 | 1 | previous screen | set from 0x214F by `exit_to_catalog` | code 0x0A68F2 | code |
| 0x2152 | 1 | exit overlay allowed | 1/0 by 0x0A694A / 0x0A6954 | code | code |
| 0x2153 | 1 | exit overlay open | set 0x0A3F2D, cleared 0x0A3FCA | code | code |
| 0x2154 | 1 | exit overlay cursor | | code 0x0A406F | code |
| 0x2155–0x2156 | 2 | exit callback | far pointer called by `exit_to_catalog`; seen 0x07FDE6 (`menu_exit_callback`) | code 0x0A68F2 | *confirmed* |
| 0x2157–0x2159 | 3 | — | no direct references | — | UNKNOWN |
| 0x215A | 1 | launch pending | set by 0x07FDE6 when the next screen is in another program; 0x07FE16 then fills the hand-off block, launches and clears it | code | code |
| 0x215B | 1 | return screen | set by the category list (0x087D5A); `main` copies it to 0x2150 (0x0A1614) | code | code |
| 0x215C | 1 | program ID | from 0x0602, or 0 after a cold boot (0x0A6543). Bank 1 with `-c 64`: 0x0012 | code | *confirmed* |
| 0x215D | 1 | system flags | bit 0 display-switch poll and idle power-off; bit 1 idle timer; bit 2 volume keys; bit 3 checked, no effect; bit 4 = port D bit 4; bit 5 cleared; bit 6 swap volume keys (config 0x2185 = 1). Seen 0x0017 | code 0x0A13CF, 0x0A3829, 0x0A39AF | *confirmed* |
| 0x215E | 1 | idle frames | += 0x2046 while no key is pressed; above 0x5DBF → `power_off`. Seen 0x03E8 | code 0x0A38A6 | *confirmed* |
| 0x215F | 1 | display poll counter | polls every 4 frames | code 0x0A3829 | code |
| 0x2160–0x2164 | 5 | — | no direct references (0x2162 seen = 2) | — | UNKNOWN |
| 0x2165 | 1 | power-switch flag | set 1 by `power_switch_check` | code 0x0A5FF2 | code |
| 0x2166–0x216A | 5 | battery buckets | counts per voltage bucket, highest first; seen 0x2166 = 1 | code 0x09FF04 | *confirmed* |
| 0x216D–0x2170 | 4 | serial-bus port | register addresses of the chosen port; seen 0x7868–0x786B (port B) | code 0x08E0C0 | *confirmed* |
| 0x2171–0x2174 | 4 | serial-bus line masks | two 32-bit masks; seen 0x0020 and 0x0040 (port B bits 5 and 6) | code 0x08E0C0 | *confirmed* |
| 0x217B–0x2180 | 6 | game-specific | e.g. 0x217D base pointer for bowling (0x0203BF), 0x217F/0x2180 test mode (0x077AFE) | code | code |
| 0x2181–0x2186 | 6 | config | see 3.6 | | |

### 3.6 Config words 0x2181–0x2186

`config_read` (0x04FD25) parses byte records (tag, high, low) from RAM 0x0000. The first tag
(0x08) gives the length and tag 0x88 ends it. Tags 0x31–0x36 go to 0x2181–0x2186. The
values below are the defaults, seen in every menu dump.

| Address | Tag | Default | Use | Status |
|---------|-----|---------|-----|--------|
| 0x2181 | 0x31 | 1 | read by 0x03FF07 | UNKNOWN |
| 0x2182 | 0x32 | 0 | no reader found | UNKNOWN |
| 0x2183 | 0x33 | 0x3F | music volume at start (`hw_config_init` 0x0A13CF) | *confirmed* |
| 0x2184 | 0x34 | 0x3F | sound-effect volume at start | *confirmed* |
| 0x2185 | 0x35 | 0 | 1 → 0x215D bit 6 (swap volume keys) | code 0x0A13CF |
| 0x2186 | 0x36 | 8 | no reader found | UNKNOWN |

### 3.7 Stack

SP starts at 0x2FFF (code 0x00F800). The lowest SP seen: 0x2F6F in the menu, 0x2F65 in a bank-1
game, 0x2F52 in a bank-3 game (*confirmed*). RAM 0x3000–0x6FFF stayed zero in every run.

## Game banks

The game banks link the same shell code, but some variables sit at other addresses. Found by
comparing the shell routines across banks; the examples are from emulator RAM dumps.

| Variables | Bank 0 | Banks 1, 2, 4–7 | Bank 3 |
|-----------|--------|-----------------|--------|
| SPU driver, video, 0x1E00–0x201C | as above | same | same |
| Battery block (state, count, samples, voltage, spare) | 0x203F–0x2043 | 0x201D–0x2021 (*confirmed*: 0x2020 = 0xFD) | 0x201D–0x2021 (*confirmed*) |
| Key states | 0x201D + code | 0x2022 + code (volume keys 0x203E/0x203F) | same as banks 1–7 |
| `input_init` variables | 0x203B–0x203E | 0x2040–0x2043 | same |
| Frame counter, callback | 0x2044, 0x2047 | same | 0x204A, 0x204D (IRQ5 handler 0x81DA) |
| Volumes | 0x214A, 0x214B | same | 0x2150, 0x2151 |
| RNG | 0x214C | same | 0x2152 (INFERRED from the shift) |
| Screen manager | 0x214E–0x2156 | same | 0x2154–0x215C |
| Launch pending, return screen | 0x215A, 0x215B | same | 0x2160, 0x2161 |
| Program ID, flags, idle | 0x215C–0x215E | same | 0x2162–0x2164 |
| Battery buckets | 0x2166–0x216A | 0x2162–0x2166 | 0x2168–0x216C |

**Bank 3 is shifted by 6 words** from 0x2044 up. Its init-data copy also starts at 0x2044,
but its first 6 words are bank-specific, so every shared variable after them moves up by 6.
Example (*confirmed*, `-c 29`, Ice Hockey, bank 3): the catalog number 29 is in 0x2155
(0x214F + 6), the program ID 0x0032 in 0x2162 (0x215C + 6), and the frame counter counts in
0x204A. For comparison, bank 1 with `-c 64` (Big Shot Checker) holds 0x0040 in 0x214F and 0x0012 in 0x215C.

## Open questions

- Meaning of 0x70B0, the bit layout of 0x782D (P_RAW_WAR), bit 5 of the 0x7808 write, and why
  start-up writes 0x7819 twice (0x1D, then 0x11). The other system, TV and TFT registers are
  named from sibling-chip documents in [hardware.md](hardware.md#system-control-clock-and-memory-controller);
  none of it is checked against a GPL16250 document.
- Whether 0x7810 behaves on the GPL16250 as on the GPL162002A (section 1). No run checked so
  far selected a bank other than the default, so it has not been tested.
- The serial bus uses port B bits 5 (SCL) and 6 (SDA), the same pins [hardware.md](hardware.md)
  gives as battery and power sense. How the board shares the pins is not known; see
  [hardware.md "Serial bus on port B"](hardware.md#serial-bus-on-port-b) for the protocol and the
  device (I2C address 0x7A, configuration record only).
- Bank 0 0x2157–0x2164 and 0x2043: no direct references; bank 3's six extra words at
  0x2044–0x2049.
- Meanings of the SPU tables 0x1E03–0x1E52 and 0x1F25–0x1FD6.
- Whether RAM above 0x2FFF exists on the real chip. The sibling GPL162004A has 28 K words of
  SRAM at 0x0000–0x6FFF (datasheet V0.5 p.11; see [hardware.md "Sources"](hardware.md#sources)),
  which would cover it, but that is another chip.
