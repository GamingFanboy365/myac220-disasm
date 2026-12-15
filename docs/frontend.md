# Interactive frontend (SDL2)

`build/myac220sdl` plays the emulated handheld in a window, with sound, keyboard and game
controller input, savestates and screenshots. It uses the same machine as the headless runner
`build/myac220emu` (src/main_emu.c); the frontend itself is `src/main_sdl.c`. It needs
[SDL2](https://wiki.libsdl.org/SDL2/Installation) (2.0.6 or newer; an SDL2-on-SDL3
`sdl2-compat` package works too). Plain `make` does not need SDL; `make sdl` builds the
frontend.

You need your own ROM dump. The frontend runs the full 128 MiB flash (menu first, or a
game with `-c`) and the single-game images that `tools/extract_games.py` cuts from it (those
boot straight into their game; no `-c`). Keep ROMs, images, savestates and screenshots out of
the repository.

## Building

The Makefile asks `sdl2-config` for compiler and linker flags. If it is not on the `PATH`, pass
them yourself: `make sdl SDL_CFLAGS="-I/path/include/SDL2" SDL_LIBS="-L/path/lib -lSDL2"`
(or `SDL_CONFIG=/path/to/sdl2-config`).

| System | Install SDL2 | Build |
|---|---|---|
| Debian, Ubuntu | `sudo apt install libsdl2-dev` | `make sdl` |
| Fedora | `sudo dnf install SDL2-devel` (Fedora 42 and later provide it with `sdl2-compat-devel`) | `make sdl` |
| Arch | `sudo pacman -S sdl2-compat` | `make sdl` |
| macOS (Homebrew) | `brew install sdl2` (installs the `sdl2-compat` formula, which provides `sdl2-config`) | `make sdl` |
| Windows (MSYS2, UCRT64 shell) | `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2 make` | `make sdl`, then run `build/myac220sdl.exe` from the same shell (it needs `SDL2.dll` from `/ucrt64/bin` on the `PATH`, or copy the DLL next to the program) |
| Windows (vcpkg, MSVC) | `vcpkg install sdl2` | compile `src/unsp.c src/cpu.c src/soc.c src/ppu.c src/spu.c src/eeprom.c src/png.c src/main_sdl.c` with the vcpkg `include/SDL2` directory on the include path, link `SDL2main.lib SDL2.lib`, subsystem console |

On Windows, `sdl2-config --libs` links with `-mwindows`, so messages (saves, screenshots,
errors) are not shown in the console; build with
`make sdl SDL_LIBS="$(sdl2-config --libs | sed 's/-mwindows//')"` to keep them.

## Running

    build/myac220sdl ROM                    # the menu, window 3x (960x720)
    build/myac220sdl ROM -c 29 -s 4         # catalog game 29 (Ice Hockey), window 4x
    build/myac220sdl games/029-ice-hockey.bin   # a single-game image from extract_games.py
    build/myac220sdl ROM -E settings.bin    # with the serial settings device (written back at exit)

## Keys

Keys are physical positions (SDL scancodes) on a US layout; other layouts use the same keys.

| Key | Button / action |
|---|---|
| Arrow keys | D-pad |
| X | A |
| Z | B |
| Backspace, Escape | Back (opens the in-game pause/exit dialog) |
| `-` (minus, keypad minus) | volume key down (port C bit 0) |
| `=` (equals, keypad plus) | volume key up (port C bit 1) |
| F5 | save the state to the savestate file |
| F7 | load the savestate file (a failed load leaves the game running as it was) |
| F12 | screenshot: `ROMNAME-FRAME.png` in the screenshot directory |
| P, Pause | pause / resume |
| N | advance one frame (pauses first; hold to step repeatedly) |
| Tab (hold) | fast forward, as fast as the host runs (no sound while held) |
| M | mute / unmute |
| F11, Alt+Enter | fullscreen on / off (desktop resolution, integer scale, black borders) |
| Ctrl+R | restart as launched (same `-c`/`-g`/`-b`, or reload the `-L` state) |
| Ctrl+Q, closing the window | quit |

The volume keys are down/up with the menu's default settings (observed in the emulator); the
settings byte 0x2185 swaps them (see [hardware.md](hardware.md)). Holding both volume keys
(or Up + Left, A + B, A + Back) while the machine starts opens the test mode.

Game controllers (anything SDL's GameController database knows; hot-plugging works): D-pad or
left stick = D-pad, A = A, B = B, Back/Select and Start = Back, left / right shoulder = volume
down / up.

## Options

Launch options are the headless runner's:

| Option | Meaning |
|---|---|
| `-c N` | start catalog game N (decimal 0-599) as the menu would |
| `-g ID` | start program ID (hex, e.g. 042); with `-c`, instead of the catalog's program |
| `-b N` | start with flash bank N selected |
| `-L FILE` | load a savestate before running (`-b/-g/-c` are then ignored) |
| `-E FILE` | attach the serial configuration device with this 1 KiB image (missing = blank); written back at exit |
| `-B` | simulate a low battery |
| `-i P:MASK:F0:F1` | hold bits MASK low on port P (A-D) from machine frame F0 to F1 |

Frontend options:

| Option | Meaning |
|---|---|
| `-s N`, `--scale N` | window size N x 320x240 (default 3); resizing keeps integer scaling |
| `--fullscreen` | start fullscreen |
| `--state FILE` | savestate file for F5/F7 (default next to the ROM: `ROM.state`, or `ROM.c029.state` with `-c 29`) |
| `--shot-dir DIR` | directory for F12 screenshots (default: the current directory) |
| `--mute` | start muted |
| `--no-audio` | open no audio device; a 60 Hz timer paces the machine |
| `-a FILE` | also write the sound to a 48 kHz stereo WAV (same bytes as the runner's `-a`) |

Test options (for scripted runs, e.g. with `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy`):

| Option | Meaning |
|---|---|
| `-f N`, `--frames N` | quit after N machine frames |
| `-o DIR`, `-e N` | write every Nth frame (and, with `-f`, the last) as `DIR/frameNNNNN.png`, named as the runner names them |
| `--dump-frame N FILE` | write machine frame N (numbered like the runner's PNGs) to FILE; repeatable |
| `--nosync` | no pacing: run as fast as possible |
| `--test-keys T:KEY:HOLD[,...]` | push an SDL key-down event for KEY (an SDL scancode name: `X`, `Up`, `F5`, `=`, `Ctrl+R`, `Alt+Return`...) at loop tick T and the key-up at T+HOLD. A tick is one pass of the main loop: one machine frame while running, 1/60 s while paused |

## Timing

The machine runs 60 frames per second (FPS in src/soc.c), and the SPU produces exactly 800
stereo samples per frame at 48 kHz (src/spu.c). The frontend queues each frame's samples with
`SDL_QueueAudio` and waits while more than 3 frames of sound are queued, so the audio device's
clock paces the machine and picture and sound cannot drift apart (about 60-70 ms of audio
latency). Without audio, or if the device stops taking samples, a 60 Hz timer paces it. The
machine needs about 1.6 x 10^6 CPU cycles per frame (96 MHz / 60). Two speed-ups in the core
leave the results unchanged: a decoded-instruction cache, and idle-loop skipping (src/cpu.c,
`cpu_run_until`): when a loop iteration wrote nothing, read no I/O register and left the CPU
exactly as it found it, the rest of the scanline is skipped in whole iterations, since nothing
outside the CPU changes within one. Most programs wait for the next frame in such a loop (the
menu's runs about 60,000 times a frame). On the cloud container this was developed on, the
headless core runs the menu at about 390 frames per second with skipping and 82 without
(Ice Hockey 457 / 83, Heroic Prince 350 / 80, Tennis 237 / 73). A host that cannot run it at
full speed plays slower and the sound breaks up: before idle-loop skipping, a Linux Mint 20
desktop ran the menu at 38 fps with choppy music; with it, the same machine holds 60 fps
and the music plays correctly (reported by the user). `MYAC_NOSKIP=1` (headless runner) turns the
skipping off, to check that it changes nothing.

The SPU writes its output to a stdio stream (`s->spu.wav`); the frontend points that at a
temporary file and reads each frame's samples back, so the core is unchanged.

## Checks

With the same inputs, the frontend's frames are byte-identical to the headless runner's:

    build/myac220emu ROM -c 29 -f 1500 -o h -e 100 -i C:200:300:305 -i C:100:700:760
    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy build/myac220sdl ROM -c 29 -f 1500 \
        -o s -e 100 --nosync --test-keys 300:X:6,700:Right:61
    cmp h/frame01400.png s/frame01400.png

and so is the sound (`-a` on both).
