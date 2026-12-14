/*
 * eeprom.c - the serial configuration device on port B.  CC0 1.0.
 *
 * What the ROM does (bank 0, see docs/hardware.md "Serial bus on port B"):
 * the menu's cold start (hw_config_init 0x0A13CF) bit-bangs an I2C-style
 * bus on port B, SCL = bit 5, SDA = bit 6, with the driver at
 * 0x08DF90-0x08EE34.  sbus_read_block (0x08EBF8) sends START, the byte
 * 0xF5 (address 0x7A, read), and reads 3-byte records into RAM 0x0000,
 * acknowledging every byte, until the record 88 F0 0F or 0x3FF bytes;
 * config_read and lcd_panel_init parse that block, and sbus_write_block
 * (0x08ED06) sends START, 0xF4 (address 0x7A, write) and writes the
 * same block back.  Neither transfer sends a memory address, so the
 * device must start at offset 0 after every START (inferred).  Nothing
 * else in the ROM talks to it; no game bank has the driver.
 *
 * This is a model of such a device: 1 KiB, sequential access from
 * offset 0, acknowledges its address and every byte, never stretches
 * the clock.  The kind of chip is not known (the address 0x7A is not
 * a 24Cxx EEPROM address); it is called an EEPROM here because it keeps
 * the configuration record across power cycles.
 *
 * Pin model (ASSUMPTION): the master drives a line when its direction
 * bit is set (output), with the level last written to the data or
 * buffer register; a line it does not drive is released (high).  The
 * bus level is the AND of the master and the device.  When the CPU reads
 * the port B data register while SDA is an input, it sees the device's
 * level during a transfer (START to STOP) and the board's power-sense
 * level (soc_t.port_in) otherwise.
 */
#include <string.h>
#include "soc.h"

#define IO(a)   (s->io[(a) - 0x7000])
#define P_DATA  0x7868
#define P_DIR   0x786A
#define SCL_BIT 0x0020
#define SDA_BIT 0x0040
#define DEV_ADDR 0xF4           /* 8-bit form; bit 0 = read */

enum { ST_IDLE, ST_RX, ST_ACK_OUT, ST_TX, ST_ACK_IN, ST_WAIT };

void sbus_reset(soc_t *s)
{
	sbus_dev_t *d = &s->sbus;
	d->latch = 0;
	d->scl = d->sda = 1;
	d->state = ST_IDLE;
	d->nbit = d->shift = d->rw = d->mack = 0;
	d->sda_out = 1;
	d->ptr = 0;
}

int sbus_attach(soc_t *s, const char *path)
{
	sbus_dev_t *d = &s->sbus;
	FILE *f;
	memset(d->mem, 0xFF, sizeof d->mem);   /* blank = erased */
	d->attached = 1;
	d->written = 0;
	sbus_reset(s);
	if (!path) return 0;
	f = fopen(path, "rb");
	if (!f) return 0;                       /* new file: blank device */
	if (fread(d->mem, 1, sizeof d->mem, f) == 0 && ferror(f)) { fclose(f); return -1; }
	fclose(f);
	return 0;
}

int sbus_save(soc_t *s, const char *path)
{
	FILE *f = fopen(path, "wb");
	if (!f) return -1;
	if (fwrite(s->sbus.mem, 1, SBUS_MEM, f) != SBUS_MEM) { fclose(f); return -1; }
	return fclose(f);
}

static void tlog(soc_t *s, const char *what, int v)
{
	if (s->sbus.trace && s->log)
		fprintf(s->log, "sbus %s %02X ptr=%03X pc=%06X frame=%llu\n", what, v & 0xFF,
			s->sbus.ptr, s->cpu.last_pc, (unsigned long long)s->frame);
}

/* the device's part of one SCL edge */
static void scl_rise(soc_t *s, int sda)
{
	sbus_dev_t *d = &s->sbus;
	if (d->state == ST_RX) {
		d->shift = (uint8_t)(d->shift << 1 | sda);
		d->nbit++;
	} else if (d->state == ST_ACK_IN) {
		d->mack = !sda;                     /* 0 = master acknowledged */
	}
}

static void tx_load(soc_t *s)
{
	sbus_dev_t *d = &s->sbus;
	d->shift = d->mem[d->ptr];
	tlog(s, "read ", d->shift);
	d->ptr = (d->ptr + 1) & (SBUS_MEM - 1);
	d->nbit = 0;
	d->state = ST_TX;
	d->sda_out = d->shift >> 7;
}

static void scl_fall(soc_t *s)
{
	sbus_dev_t *d = &s->sbus;
	switch (d->state) {
	case ST_RX:
		if (d->nbit < 8) break;
		if (d->rw == 2) {                    /* address byte */
			if ((d->shift & 0xFE) != DEV_ADDR) { tlog(s, "other", d->shift); d->state = ST_WAIT; break; }
			d->rw = d->shift & 1;
			tlog(s, d->rw ? "addrR" : "addrW", d->shift);
		} else {                             /* data byte from the master */
			tlog(s, "write", d->shift);
			d->mem[d->ptr] = d->shift;
			d->ptr = (d->ptr + 1) & (SBUS_MEM - 1);
			d->written = 1;
		}
		d->sda_out = 0;                      /* acknowledge */
		d->state = ST_ACK_OUT;
		break;
	case ST_ACK_OUT:
		d->sda_out = 1;
		if (d->rw == 1) tx_load(s);
		else { d->state = ST_RX; d->nbit = 0; d->shift = 0; }
		break;
	case ST_TX:
		if (++d->nbit < 8) d->sda_out = (d->shift >> (7 - d->nbit)) & 1;
		else { d->sda_out = 1; d->state = ST_ACK_IN; d->mack = 0; }
		break;
	case ST_ACK_IN:
		if (d->mack) tx_load(s);
		else d->state = ST_WAIT;             /* not acknowledged: done */
		break;
	}
}

void sbus_pins_changed(soc_t *s)
{
	sbus_dev_t *d = &s->sbus;
	uint16_t dir = IO(P_DIR);
	int scl, msda, sda;
	if (!d->attached) return;
	scl = (dir & SCL_BIT) ? !!(d->latch & SCL_BIT) : 1;
	msda = (dir & SDA_BIT) ? !!(d->latch & SDA_BIT) : 1;
	sda = msda & d->sda_out;
	if (scl && d->scl && sda != d->sda) {
		if (!sda) {                          /* START (or repeated START) */
			d->state = ST_RX; d->rw = 2; d->nbit = 0; d->shift = 0;
			d->ptr = 0; d->sda_out = 1;
			tlog(s, "start", 0);
		} else if (d->state != ST_IDLE) {    /* STOP */
			d->state = ST_IDLE; d->sda_out = 1;
			tlog(s, "stop ", 0);
		}
	} else if (scl && !d->scl) {
		scl_rise(s, msda & d->sda_out);
	} else if (!scl && d->scl) {
		scl_fall(s);
	}
	d->scl = (uint8_t)scl;
	/* the device may have changed its own output on this edge */
	d->sda = (uint8_t)(msda & d->sda_out);
}

uint16_t sbus_read_port(soc_t *s, uint16_t v)
{
	sbus_dev_t *d = &s->sbus;
	if (!d->attached || (IO(P_DIR) & SDA_BIT) || d->state == ST_IDLE) return v;
	return (v & ~SDA_BIT) | (d->sda_out ? SDA_BIT : 0);
}
