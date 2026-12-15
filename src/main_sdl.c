/*
 * main_sdl.c - interactive SDL2 frontend for the in-house emulator.  CC0 1.0.
 *
 * Build: make sdl   (needs SDL2 development files; see docs/frontend.md)
 *
 *   myac220sdl ROM [options]
 *
 * ROM is your own 128 MiB flash dump, or a single-game image made by
 * tools/extract_games.py (those boot straight into their game: no -c).
 *
 * Launch options (as in the headless runner, src/main_emu.c):
 *     -c N          start catalog game N (decimal 0-599) as the menu would
 *     -g ID         start program ID (hex, e.g. 042); with -c, use it
 *                   instead of the catalog table's program
 *     -b N          start with flash bank N selected
 *     -L FILE       load a savestate before running (-b/-g/-c ignored)
 *     -E FILE       attach the serial configuration device with the 1 KiB
 *                   image in FILE (missing = blank); written back at exit
 *     -B            simulate a low battery
 *     -i P:MASK:F0:F1  hold bits MASK low on port P (A-D) from machine
 *                   frame F0 to F1 (scripted input, as in the runner)
 * Frontend options:
 *     -s N, --scale N   window size: N times 320x240 (default 3)
 *     --fullscreen      start in (desktop) fullscreen
 *     --state FILE      savestate file for F5/F7 (default: next to the
 *                       ROM, ROM.state, or ROM.cNNN.state with -c)
 *     --shot-dir DIR    where F12 screenshots go (default: current dir)
 *     --mute            start with the sound muted (M toggles)
 *     --no-audio        do not open an audio device (timer pacing)
 *     -a FILE           also write the sound as a 48 kHz stereo WAV, as the
 *                       runner's -a does (it comes from your ROM: keep it
 *                       out of the repo)
 * Test options (useful with SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy):
 *     -f N, --frames N  quit after N machine frames have run
 *     -o DIR, -e N      write every Nth frame as DIR/frameNNNNN.png, named
 *                       and timed exactly as the headless runner does
 *     --dump-frame N FILE   write machine frame N as a PNG (N counts like
 *                       the runner's frameNNNNN.png names); repeatable
 *     --nosync          run as fast as possible (no audio/timer pacing)
 *     --test-keys SPEC  inject SDL key events: SPEC is T:KEY:HOLD[,...];
 *                       key KEY (an SDL scancode name such as X, Up, F5,
 *                       Backspace; prefix Ctrl+ or Alt+ for a modifier)
 *                       goes down at loop tick T and up at tick T+HOLD.
 *                       One tick is one pass of the main loop: one
 *                       machine frame while running, 1/60 s while paused.
 *
 * Keys (positions on a US keyboard; scancodes, so other layouts use the
 * same physical keys):
 *     Arrow keys          D-pad
 *     X                   A
 *     Z                   B
 *     Backspace, Escape   Back (opens the in-game pause/exit dialog)
 *     - (minus)           volume key down (port C bit 0)
 *     = (equals)          volume key up   (port C bit 1)
 *                         (down/up with the default settings, observed in
 *                         the menu; the configuration byte 0x2185 swaps them)
 *                         (hold both at start-up for the test mode)
 *     F5 / F7             save / load the savestate file
 *     F12                 screenshot (PNG)
 *     P or Pause          pause / resume
 *     N                   advance one frame (pauses first)
 *     Tab (hold)          fast forward (sound off while held)
 *     M                   mute / unmute
 *     F11, Alt+Enter      fullscreen on/off
 *     Ctrl+R              restart as launched (same -c/-g/-b/-L)
 *     Ctrl+Q, close window  quit
 * Game controller (SDL_GameController): D-pad or left stick, A -> A,
 * B -> B, Back/Select and Start -> Back, shoulder buttons -> volume
 * down / up.
 *
 * Timing: the machine runs 60 video frames per second (FPS in src/soc.c)
 * and its SPU writes 800 stereo samples per frame at 48 kHz.  With audio,
 * the loop is paced by the SDL audio queue (it waits while more than
 * AUDIO_AHEAD frames of sound are queued), so sound and picture stay in
 * step; without audio (or if the device stops consuming) a 60 Hz timer
 * paces it.
 *
 * Sound capture: the SPU (src/spu.c) writes its 16-bit samples to the
 * stdio stream in s->spu.wav.  The frontend points that at a temporary
 * file and reads the samples back after each frame, so the core needs no
 * changes.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include "soc.h"
#include "png.h"

#define MACHINE_FPS   60        /* FPS in src/soc.c */
#define AUDIO_HZ      48000     /* OUT_HZ in src/spu.c */
#define AUDIO_AHEAD   3         /* frames of sound to keep queued */
#define MAX_PRESS     256
#define MAX_DUMP      64
#define MAX_TKEY      256
#define MAX_PADS      8

/* port C buttons, active low (docs/hardware.md) */
enum {
	BTN_VOLDOWN = 0x001, BTN_VOLUP = 0x002,
	BTN_UP = 0x020, BTN_DOWN = 0x040, BTN_LEFT = 0x080, BTN_RIGHT = 0x100,
	BTN_A = 0x200, BTN_B = 0x400, BTN_BACK = 0x800
};

typedef struct { int port; uint16_t mask; long f0, f1; } press_t;
typedef struct { long frame; const char *path; } dump_t;
typedef struct { long tick; SDL_Scancode sc; Uint16 mod; int down; } tkey_t;

static soc_t s;
static soc_t backup;                     /* machine before an F7 load */

/* options */
static const char *rom_path, *load_path, *sbus_path, *state_path, *shot_dir = ".";
static const char *outdir;
static long every = 60, quit_after = -1, catalog = -1, game = -1;
static int bank, low_battery, scale = 3, start_fs, mute, no_audio, nosync;
static press_t presses[MAX_PRESS];
static int npress;
static dump_t dumps[MAX_DUMP];
static int ndump;
static tkey_t tkeys[MAX_TKEY];
static int ntkey;
static char state_buf[1024];

/* SDL */
static SDL_Window *win;
static SDL_Renderer *ren;
static SDL_Texture *tex;
static SDL_AudioDeviceID adev;
static SDL_GameController *pads[MAX_PADS];
static int fullscreen;

/* sound capture */
static FILE *snd;
static char snd_tmpname[1024];
static const char *wav_path;
static FILE *wav;
static uint32_t wav_bytes;

/* run state */
static Uint8 keys[SDL_NUM_SCANCODES];   /* held keys, from events */
static int paused, step, fast, halted, running = 1;
static int timer_pacing;                /* 1: no audio pacing */
static Uint64 next_tick;

static const char key_help[] =
		"keys: arrows, X = A, Z = B, Backspace/Esc = Back, -/= volume down/up,\n"
		"      F5 save, F7 load, F12 screenshot, P pause, N frame advance,\n"
		"      Tab fast forward, M mute, F11/Alt+Enter fullscreen, Ctrl+R restart,\n"
		"      Ctrl+Q quit (see the top of src/main_sdl.c, docs/frontend.md)\n";

static void usage(void)
{
	fprintf(stderr,
		"usage: myac220sdl ROM [-c N] [-g ID] [-b N] [-L state] [-E eeprom] [-B]\n"
		"                  [-i P:MASK:F0:F1] [-s scale] [--fullscreen] [--state FILE]\n"
		"                  [--shot-dir DIR] [--mute] [--no-audio] [-a out.wav]\n"
		"                  [-f frames] [-o DIR] [-e N] [--dump-frame N FILE] [--nosync]\n"
		"                  [--test-keys T:KEY:HOLD,...]\n%s", key_help);
}

/* ------------------------------------------------------------------ */
/* machine start-up, as in src/main_emu.c */

static int launch(int first)
{
	long g = game, cat = catalog;
	int b = bank;

	if (!first) soc_reset(&s);
	if (load_path) {
		if (soc_load_state(&s, load_path)) return -1;
		if (first && (catalog >= 0 || game >= 0 || bank))
			fprintf(stderr, "-b/-g/-c ignored: the state sets the bank\n");
		fprintf(stderr, "loaded %s: frame %llu, bank %d, pc=%06X\n", load_path,
			(unsigned long long)s.frame, s.bank, cpu_pc22(&s.cpu));
		return 0;
	}
	if (cat >= 0) {
		int prog = g >= 0 ? (int)g : soc_catalog_program(&s, (int)cat);
		if (prog < 0) { fprintf(stderr, "catalog %ld has no game (force one with -g)\n", cat); return -1; }
		fprintf(stderr, "catalog %ld -> program %02X (bank %d)\n", cat, prog, prog >> 4);
		b = prog >> 4;
		g = prog;
	}
	soc_preset_bank(&s, b);
	if (g >= 0) soc_preset_game(&s, (uint16_t)g);
	if (cat >= 0) soc_preset_handoff(&s, (uint16_t)cat);
	return 0;
}

/* ------------------------------------------------------------------ */
/* sound */

static int snd_open(void)
{
	snd = tmpfile();
	if (!snd) {
		/* some C libraries (old Windows ones) cannot create tmpfile()s */
		const char *d = getenv("TMPDIR");
		if (!d) d = getenv("TEMP");
		if (!d) d = getenv("TMP");
		if (!d) d = ".";
		snprintf(snd_tmpname, sizeof snd_tmpname, "%s/myac220sdl-%lu.snd", d, (unsigned long)SDL_GetTicks());
		snd = fopen(snd_tmpname, "w+b");
		if (!snd) { snd_tmpname[0] = 0; return -1; }
	}
	s.spu.wav = snd;
	return 0;
}

static void wav_header(void)
{
	static const uint32_t fmt[4] = { 16, 0x00020001u, AUDIO_HZ, AUDIO_HZ * 4 };
	uint8_t h[44];
	memcpy(h, "RIFF", 4);
	for (int i = 0; i < 4; i++) h[4 + i] = (uint8_t)((36 + wav_bytes) >> 8 * i);
	memcpy(h + 8, "WAVEfmt ", 8);
	for (int k = 0; k < 4; k++)
		for (int i = 0; i < 4; i++) h[16 + 4 * k + i] = (uint8_t)(fmt[k] >> 8 * i);
	h[32] = 4; h[33] = 0; h[34] = 16; h[35] = 0;     /* block align, bits */
	memcpy(h + 36, "data", 4);
	for (int i = 0; i < 4; i++) h[40 + i] = (uint8_t)(wav_bytes >> 8 * i);
	fseek(wav, 0, SEEK_SET);
	fwrite(h, 1, sizeof h, wav);
}

static void snd_close(void)
{
	if (wav) { wav_header(); fclose(wav); wav = NULL; }
	if (!snd) return;
	s.spu.wav = NULL;
	fclose(snd);
	if (snd_tmpname[0]) remove(snd_tmpname);
	snd = NULL;
}

static void audio_resync(void)
{
	static int16_t zero[AUDIO_HZ / MACHINE_FPS * 2 * 2];  /* 2 frames, stereo */
	if (!adev || timer_pacing) return;
	SDL_ClearQueuedAudio(adev);
	SDL_QueueAudio(adev, zero, sizeof zero);  /* two frames of cushion */
}

/* take the samples the SPU wrote during the last frame */
static void snd_collect(void)
{
	static uint8_t raw[65536];
	static int16_t pcm[32768];
	long n;

	if (!snd) return;
	n = ftell(snd);
	if (n <= 0) return;
	fseek(snd, 0, SEEK_SET);
	while (n > 0) {
		size_t want = n > (long)sizeof raw ? sizeof raw : (size_t)n;
		size_t got = fread(raw, 1, want, snd), i;
		if (!got) break;
		n -= (long)got;
		if (wav) { fwrite(raw, 1, got, wav); wav_bytes += (uint32_t)got; }
		if (!adev || fast || timer_pacing) continue;
		for (i = 0; i + 1 < got; i += 2) {
			int16_t v = (int16_t)(raw[i] | raw[i + 1] << 8);
			pcm[i / 2] = mute ? 0 : v;
		}
		SDL_QueueAudio(adev, pcm, (Uint32)(got / 4 * 4));
	}
	fseek(snd, 0, SEEK_SET);
}

static void open_audio(void)
{
	SDL_AudioSpec want, have;

	if (no_audio) return;
	if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
		fprintf(stderr, "no audio: %s\n", SDL_GetError());
		return;
	}
	SDL_zero(want);
	want.freq = AUDIO_HZ;
	want.format = AUDIO_S16SYS;
	want.channels = 2;
	want.samples = 512;
	want.callback = NULL;                   /* SDL_QueueAudio */
	adev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
	if (!adev) { fprintf(stderr, "no audio: %s\n", SDL_GetError()); return; }
	audio_resync();
	SDL_PauseAudioDevice(adev, 0);
}

/* ------------------------------------------------------------------ */
/* pacing */

static void pace_timer(void)
{
	Uint64 freq = SDL_GetPerformanceFrequency();
	Uint64 period = freq / MACHINE_FPS;
	Uint64 now = SDL_GetPerformanceCounter();
	if (!next_tick || now > next_tick + freq / 10) next_tick = now;  /* fell behind: resync */
	next_tick += period;
	now = SDL_GetPerformanceCounter();
	if (next_tick > now) {
		Uint32 ms = (Uint32)((next_tick - now) * 1000 / freq);
		if (ms) SDL_Delay(ms);
		while (SDL_GetPerformanceCounter() < next_tick) ;  /* < 1 ms */
	}
}

static void pace(void)
{
	const Uint32 target = AUDIO_HZ / MACHINE_FPS * 4 * AUDIO_AHEAD;
	Uint32 t0, q0;

	if (nosync || fast) { next_tick = 0; return; }
	if (!adev || timer_pacing) { pace_timer(); return; }
	t0 = SDL_GetTicks();
	q0 = SDL_GetQueuedAudioSize(adev);
	while (SDL_GetQueuedAudioSize(adev) > target) {
		if (SDL_GetTicks() - t0 > 250 && SDL_GetQueuedAudioSize(adev) >= q0) {
			/* the device is not taking samples (a dummy driver?) */
			fprintf(stderr, "audio device stalled: pacing with a timer, sound off\n");
			SDL_ClearQueuedAudio(adev);
			timer_pacing = 1;
			next_tick = 0;
			return;
		}
		SDL_Delay(1);
	}
}

/* ------------------------------------------------------------------ */
/* video */

static void set_title(double fps)
{
	char t[512];
	const char *base = strrchr(rom_path, '/');
	const char *b2 = strrchr(rom_path, '\\');
	if (b2 && (!base || b2 > base)) base = b2;
	base = base ? base + 1 : rom_path;
	snprintf(t, sizeof t, "myac220 - %s%s%s%s - %.0f fps", base,
		halted ? " [halted]" : paused ? " [paused]" : "",
		fast ? " [fast]" : "", mute ? " [mute]" : "", fps);
	SDL_SetWindowTitle(win, t);
}

static void present(void)
{
	SDL_UpdateTexture(tex, NULL, s.fb, SCREEN_W * 4);
	SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
	SDL_RenderClear(ren);
	SDL_RenderCopy(ren, tex, NULL, NULL);
	SDL_RenderPresent(ren);
}

static void toggle_fullscreen(void)
{
	fullscreen = !fullscreen;
	if (SDL_SetWindowFullscreen(win, fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0)) {
		fprintf(stderr, "fullscreen: %s\n", SDL_GetError());
		fullscreen = !fullscreen;
	}
}

static int file_exists(const char *p)
{
	FILE *f = fopen(p, "rb");
	if (f) fclose(f);
	return f != NULL;
}

static void screenshot(void)
{
	char path[1200], stem[512];
	const char *base = strrchr(rom_path, '/'), *b2 = strrchr(rom_path, '\\'), *dot;
	if (b2 && (!base || b2 > base)) base = b2;
	base = base ? base + 1 : rom_path;
	snprintf(stem, sizeof stem, "%s", base);
	dot = strrchr(stem, '.');
	if (dot && dot != stem) stem[dot - stem] = 0;
	snprintf(path, sizeof path, "%s/%s-%06llu.png", shot_dir, stem, (unsigned long long)s.frame);
	for (int k = 2; file_exists(path) && k < 1000; k++)
		snprintf(path, sizeof path, "%s/%s-%06llu-%d.png", shot_dir, stem, (unsigned long long)s.frame, k);
	if (png_write_rgb(path, s.fb, SCREEN_W, SCREEN_H)) fprintf(stderr, "cannot write %s\n", path);
	else fprintf(stderr, "screenshot %s\n", path);
}

/* ------------------------------------------------------------------ */
/* savestates */

static void save_state(void)
{
	char tmp[1100];
	snprintf(tmp, sizeof tmp, "%s.tmp", state_path);
	if (soc_save_state(&s, tmp)) { remove(tmp); return; }
	remove(state_path);                     /* rename() will not replace on Windows */
	if (rename(tmp, state_path)) { fprintf(stderr, "cannot rename %s to %s\n", tmp, state_path); return; }
	fprintf(stderr, "saved %s at frame %llu\n", state_path, (unsigned long long)s.frame);
}

static void load_state(void)
{
	memcpy(&backup, &s, sizeof s);
	if (soc_load_state(&s, state_path)) {
		memcpy(&s, &backup, sizeof s);      /* keep running as before */
		fprintf(stderr, "load failed: the game continues as it was\n");
		return;
	}
	halted = 0;
	fprintf(stderr, "loaded %s: frame %llu, bank %d\n", state_path, (unsigned long long)s.frame, s.bank);
	audio_resync();
}

/* ------------------------------------------------------------------ */
/* input */

static uint16_t read_buttons(void)
{
	uint16_t b = 0;
	if (keys[SDL_SCANCODE_UP]) b |= BTN_UP;
	if (keys[SDL_SCANCODE_DOWN]) b |= BTN_DOWN;
	if (keys[SDL_SCANCODE_LEFT]) b |= BTN_LEFT;
	if (keys[SDL_SCANCODE_RIGHT]) b |= BTN_RIGHT;
	if (keys[SDL_SCANCODE_X]) b |= BTN_A;
	if (keys[SDL_SCANCODE_Z]) b |= BTN_B;
	if (keys[SDL_SCANCODE_BACKSPACE] || keys[SDL_SCANCODE_ESCAPE]) b |= BTN_BACK;
	if (keys[SDL_SCANCODE_MINUS] || keys[SDL_SCANCODE_KP_MINUS]) b |= BTN_VOLDOWN;
	if (keys[SDL_SCANCODE_EQUALS] || keys[SDL_SCANCODE_KP_PLUS]) b |= BTN_VOLUP;
	for (int i = 0; i < MAX_PADS; i++) {
		SDL_GameController *p = pads[i];
		const int dead = 16000;
		if (!p) continue;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_UP)) b |= BTN_UP;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_DOWN)) b |= BTN_DOWN;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_LEFT)) b |= BTN_LEFT;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) b |= BTN_RIGHT;
		if (SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTY) < -dead) b |= BTN_UP;
		if (SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTY) > dead) b |= BTN_DOWN;
		if (SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTX) < -dead) b |= BTN_LEFT;
		if (SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTX) > dead) b |= BTN_RIGHT;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_A)) b |= BTN_A;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_B)) b |= BTN_B;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_BACK) ||
		    SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_START)) b |= BTN_BACK;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_LEFTSHOULDER)) b |= BTN_VOLDOWN;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) b |= BTN_VOLUP;
	}
	return b;
}

static void pad_added(int index)
{
	SDL_GameController *p;
	SDL_JoystickID id;
	int i, slot = -1;

	if (!SDL_IsGameController(index)) return;
	id = SDL_JoystickGetDeviceInstanceID(index);
	for (i = 0; i < MAX_PADS; i++) {
		if (pads[i] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pads[i])) == id) return;
		if (!pads[i] && slot < 0) slot = i;
	}
	if (slot < 0) return;
	p = SDL_GameControllerOpen(index);
	if (!p) { fprintf(stderr, "controller %d: %s\n", index, SDL_GetError()); return; }
	pads[slot] = p;
	fprintf(stderr, "controller: %s\n", SDL_GameControllerName(p) ? SDL_GameControllerName(p) : "(unnamed)");
}

static void pad_removed(SDL_JoystickID id)
{
	for (int i = 0; i < MAX_PADS; i++)
		if (pads[i] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pads[i])) == id) {
			SDL_GameControllerClose(pads[i]);
			pads[i] = NULL;
		}
}

static void hotkey(const SDL_KeyboardEvent *k)
{
	SDL_Scancode sc = k->keysym.scancode;
	Uint16 mod = k->keysym.mod;

	if (k->repeat && sc != SDL_SCANCODE_N) return;
	if ((mod & KMOD_CTRL) && sc == SDL_SCANCODE_Q) { running = 0; return; }
	if ((mod & KMOD_CTRL) && sc == SDL_SCANCODE_R) {
		fprintf(stderr, "restart\n");
		if (launch(0)) { fprintf(stderr, "restart failed\n"); running = 0; }
		halted = 0;
		audio_resync();
		return;
	}
	if ((mod & KMOD_ALT) && (sc == SDL_SCANCODE_RETURN || sc == SDL_SCANCODE_KP_ENTER)) { toggle_fullscreen(); return; }
	switch (sc) {
	case SDL_SCANCODE_F11: toggle_fullscreen(); break;
	case SDL_SCANCODE_F5: save_state(); break;
	case SDL_SCANCODE_F7: load_state(); break;
	case SDL_SCANCODE_F12: screenshot(); break;
	case SDL_SCANCODE_P:
	case SDL_SCANCODE_PAUSE:
		paused = !paused;
		if (!paused) audio_resync();
		break;
	case SDL_SCANCODE_N: paused = 1; step = 1; break;
	case SDL_SCANCODE_M: mute = !mute; break;
	default: break;
	}
}

static void handle_events(void)
{
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		switch (e.type) {
		case SDL_QUIT: running = 0; break;
		case SDL_KEYDOWN:
			keys[e.key.keysym.scancode] = 1;
			hotkey(&e.key);
			break;
		case SDL_KEYUP:
			keys[e.key.keysym.scancode] = 0;
			break;
		case SDL_WINDOWEVENT:
			if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) memset(keys, 0, sizeof keys);
			break;
		case SDL_CONTROLLERDEVICEADDED: pad_added(e.cdevice.which); break;
		case SDL_CONTROLLERDEVICEREMOVED: pad_removed(e.cdevice.which); break;
		default: break;
		}
	}
	{
		int f = keys[SDL_SCANCODE_TAB];
		if (f != fast) { fast = f; if (!fast) audio_resync(); }
	}
}

/* push the scripted key events for this loop tick */
static void inject_keys(long tick)
{
	for (int i = 0; i < ntkey; i++) {
		SDL_Event e;
		if (tkeys[i].tick != tick) continue;
		SDL_zero(e);
		e.type = tkeys[i].down ? SDL_KEYDOWN : SDL_KEYUP;
		e.key.timestamp = SDL_GetTicks();
		e.key.windowID = SDL_GetWindowID(win);
		e.key.state = tkeys[i].down ? SDL_PRESSED : SDL_RELEASED;
		e.key.keysym.scancode = tkeys[i].sc;
		e.key.keysym.sym = SDL_GetKeyFromScancode(tkeys[i].sc);
		e.key.keysym.mod = tkeys[i].mod;
		if (SDL_PushEvent(&e) < 0) fprintf(stderr, "test key: %s\n", SDL_GetError());
	}
}

static int parse_test_keys(const char *spec)
{
	while (*spec) {
		char name[64];
		long t, hold;
		int n = 0;
		Uint16 mod = 0;
		SDL_Scancode sc;
		if (sscanf(spec, "%ld:%63[^:]:%ld%n", &t, name, &hold, &n) < 3 || !n) return -1;
		spec += n;
		if (*spec == ',') spec++;
		{
			char *k = name;
			for (;;) {
				if (!SDL_strncasecmp(k, "Ctrl+", 5)) { mod |= KMOD_LCTRL; k += 5; }
				else if (!SDL_strncasecmp(k, "Alt+", 4)) { mod |= KMOD_LALT; k += 4; }
				else break;
			}
			sc = SDL_GetScancodeFromName(k);
			if (sc == SDL_SCANCODE_UNKNOWN) { fprintf(stderr, "unknown key name '%s'\n", k); return -1; }
		}
		if (ntkey + 2 > MAX_TKEY) return -1;
		tkeys[ntkey++] = (tkey_t){ t, sc, mod, 1 };
		tkeys[ntkey++] = (tkey_t){ t + (hold > 0 ? hold : 1), sc, mod, 0 };
	}
	return 0;
}

/* ------------------------------------------------------------------ */

static void run_one_frame(void)
{
	long f = (long)s.frame;
	uint16_t btn = read_buttons();

	/* the same port defaults as the headless runner */
	for (int p = 0; p < 4; p++) s.port_in[p] = 0xffff;
	s.port_in[1] &= ~0x0040;                /* power/standby sense: on */
	if (!low_battery) s.port_in[1] &= ~0x0020;  /* battery fine */
	for (int k = 0; k < npress; k++)
		if (f >= presses[k].f0 && f <= presses[k].f1)
			s.port_in[presses[k].port] &= ~presses[k].mask;
	s.port_in[2] &= ~btn;

	soc_run_frame(&s);
	snd_collect();
}

int main(int argc, char **argv)
{
	long start_frame, tick = 0, fps_frames = 0;
	Uint32 fps_t0;
	int ret = 0;

	for (int i = 1; i < argc; i++) {
		const char *a = argv[i];
		int more = i + 1 < argc;
		if (!strcmp(a, "-c") && more) catalog = strtol(argv[++i], 0, 10);
		else if (!strcmp(a, "-g") && more) game = strtol(argv[++i], 0, 16);
		else if (!strcmp(a, "-b") && more) bank = (int)strtol(argv[++i], 0, 0);
		else if (!strcmp(a, "-L") && more) load_path = argv[++i];
		else if (!strcmp(a, "-E") && more) sbus_path = argv[++i];
		else if (!strcmp(a, "-B")) low_battery = 1;
		else if (!strcmp(a, "-i") && more) {
			char p; unsigned m; long f0, f1;
			if (npress < MAX_PRESS && sscanf(argv[++i], "%c:%x:%ld:%ld", &p, &m, &f0, &f1) == 4
			    && p >= 'A' && p <= 'D') {
				presses[npress++] = (press_t){ p - 'A', (uint16_t)m, f0, f1 };
			} else { fprintf(stderr, "bad -i %s\n", argv[i]); return 1; }
		}
		else if ((!strcmp(a, "-s") || !strcmp(a, "--scale")) && more) scale = (int)strtol(argv[++i], 0, 10);
		else if (!strcmp(a, "--fullscreen")) start_fs = 1;
		else if (!strcmp(a, "--state") && more) state_path = argv[++i];
		else if (!strcmp(a, "--shot-dir") && more) shot_dir = argv[++i];
		else if (!strcmp(a, "--mute")) mute = 1;
		else if (!strcmp(a, "--no-audio")) no_audio = 1;
		else if (!strcmp(a, "-a") && more) wav_path = argv[++i];
		else if ((!strcmp(a, "-f") || !strcmp(a, "--frames") || !strcmp(a, "--quit-after")) && more)
			quit_after = strtol(argv[++i], 0, 0);
		else if (!strcmp(a, "-o") && more) outdir = argv[++i];
		else if (!strcmp(a, "-e") && more) every = strtol(argv[++i], 0, 0);
		else if (!strcmp(a, "--dump-frame") && i + 2 < argc && ndump < MAX_DUMP) {
			dumps[ndump].frame = strtol(argv[++i], 0, 10);
			dumps[ndump++].path = argv[++i];
		}
		else if (!strcmp(a, "--nosync")) nosync = 1;
		else if (!strcmp(a, "--test-keys") && more) {
			if (parse_test_keys(argv[++i])) { fprintf(stderr, "bad --test-keys %s\n", argv[i]); return 1; }
		}
		else if (!strcmp(a, "-h") || !strcmp(a, "--help")) { usage(); return 0; }
		else if (a[0] != '-' && !rom_path) rom_path = a;
		else { fprintf(stderr, "unknown option %s\n", a); usage(); return 1; }
	}
	if (!rom_path) { usage(); return 1; }
	if (scale < 1) scale = 1;
	if (every < 1) every = 1;
	if (!state_path) {
		if (catalog >= 0) snprintf(state_buf, sizeof state_buf, "%s.c%03ld.state", rom_path, catalog);
		else snprintf(state_buf, sizeof state_buf, "%s.state", rom_path);
		state_path = state_buf;
	}

	/* machine, set up as src/main_emu.c does */
	soc_init(&s);
	if (soc_load_rom(&s, rom_path)) { fprintf(stderr, "cannot read %s\n", rom_path); return 1; }
	s.log = stderr;
	soc_reset(&s);
	if (sbus_path && sbus_attach(&s, sbus_path)) { fprintf(stderr, "cannot read %s\n", sbus_path); return 1; }
	if (launch(1)) return 1;
	s.watch = 0xffffffff;
	s.rwatch_lo = 1; s.rwatch_hi = 0;
	s.dma_break = 0xffffffff;
	if (snd_open()) fprintf(stderr, "cannot create a temporary file: no sound\n");
	if (wav_path) {
		if (!snd || !(wav = fopen(wav_path, "wb"))) { fprintf(stderr, "cannot write %s\n", wav_path); return 1; }
		wav_header();
	}

	/* SDL */
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
		fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
		return 1;
	}
	if (SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER))
		fprintf(stderr, "no game controllers: %s\n", SDL_GetError());
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");   /* nearest */
	win = SDL_CreateWindow("myac220", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		SCREEN_W * scale, SCREEN_H * scale, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
	if (!win) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); SDL_Quit(); return 1; }
	SDL_SetWindowMinimumSize(win, SCREEN_W, SCREEN_H);
	ren = SDL_CreateRenderer(win, -1, 0);
	if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
	if (!ren) { fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError()); SDL_Quit(); return 1; }
	SDL_RenderSetLogicalSize(ren, SCREEN_W, SCREEN_H);
	SDL_RenderSetIntegerScale(ren, SDL_TRUE);
	tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, SCREEN_W, SCREEN_H);
	if (!tex) { fprintf(stderr, "SDL_CreateTexture: %s\n", SDL_GetError()); SDL_Quit(); return 1; }
	if (start_fs) toggle_fullscreen();
	for (int i = 0; i < SDL_NumJoysticks(); i++) pad_added(i);
	open_audio();
	fprintf(stderr, "%ssavestate file: %s\n", key_help, state_path);

	start_frame = (long)s.frame;
	fps_t0 = SDL_GetTicks();
	set_title(0);
	while (running) {
		int ran = 0;
		inject_keys(tick);
		handle_events();
		if (!running) break;
		if (!halted && (!paused || step)) {
			long f = (long)s.frame;
			run_one_frame();
			step = 0;
			ran = 1;
			fps_frames++;
			for (int k = 0; k < ndump; k++)
				if (dumps[k].frame == f && png_write_rgb(dumps[k].path, s.fb, SCREEN_W, SCREEN_H))
					fprintf(stderr, "cannot write %s\n", dumps[k].path);
			if (outdir && (f % every == 0 || (quit_after >= 0 && f == start_frame + quit_after - 1))) {
				char path[1200];
				snprintf(path, sizeof path, "%s/frame%05ld.png", outdir, f);
				png_write_rgb(path, s.fb, SCREEN_W, SCREEN_H);
			}
			if (s.cpu.halted) {
				fprintf(stderr, "CPU halted (%s) at %06X, frame %llu\n",
					s.cpu.halted == 1 ? "invalid opcode" : "hook", s.cpu.last_pc,
					(unsigned long long)s.frame);
				halted = 1;
				ret = 2;
				if (quit_after >= 0) running = 0;
			}
			if (quit_after >= 0 && (long)s.frame - start_frame >= quit_after) running = 0;
		}
		present();
		if (ran) pace();
		else if (!nosync) SDL_Delay(1000 / MACHINE_FPS);
		tick++;
		if (SDL_GetTicks() - fps_t0 >= 500) {
			set_title(fps_frames * 1000.0 / (SDL_GetTicks() - fps_t0));
			fps_t0 = SDL_GetTicks();
			fps_frames = 0;
		}
	}

	fprintf(stderr, "ran %ld frames, pc=%06X\n", (long)s.frame - start_frame, cpu_pc22(&s.cpu));
	if (sbus_path && sbus_save(&s, sbus_path)) { fprintf(stderr, "cannot write %s\n", sbus_path); ret = 1; }
	snd_close();
	if (adev) SDL_CloseAudioDevice(adev);
	for (int i = 0; i < MAX_PADS; i++) if (pads[i]) SDL_GameControllerClose(pads[i]);
	SDL_DestroyTexture(tex);
	SDL_DestroyRenderer(ren);
	SDL_DestroyWindow(win);
	SDL_Quit();
	return ret;
}
