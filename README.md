# CHIP-8 Emulator

A CHIP-8 interpreter written in C, with an SDL2 front end for graphics,
keyboard input, and audio.

![DinoRun gameplay with W-key jump](resources/dinorun-gameplay.gif)

**Target variant:** classic CHIP-8 for the COSMAC VIP (Joseph Weisbecker, 1977).
See [Compatibility](#compatibility) for the behavior chosen for ambiguous
opcodes.

## Overview

- 4 KiB of RAM, 16 8-bit registers (`V0` through `VF`), 12-bit `I`, 16-entry
  stack
- 64x32 monochrome display and a 16-key hexadecimal keypad
- Delay and sound timers at 60 Hz, with an audible square-wave beep
- Built-in font data for hexadecimal characters
- 720 instructions per second by default, adjustable with `+`/`-`

## Features

- Fetch-decode-execute cycle using an opcode dispatch table
- ROM loading with size validation
- CHIP-8 CPU instructions for arithmetic, flow control, drawing, keypad input,
  timers, memory, and random values
- Green-phosphor-style SDL2 graphics and SDL2 keyboard input
- SDL2 audio output: a 440 Hz square-wave beep, muted or unmuted with `M`
- Bundled example ROMs and Timendus CHIP-8 test ROMs
- Compile-time opcode tracing via `DEBUG_MODE` in `srcs/chip8.h` (disabled by
  default; set to `1` and rebuild)

## Requirements

- A C compiler, `make`, and a POSIX-compatible environment
- SDL2 and SDL2_gfx

On Debian or Ubuntu:

```sh
sudo apt install build-essential libsdl2-dev libsdl2-gfx-dev
```

## Build and Run

From the repository root:

```sh
make
./chip8 roms/examples/PONG
```

The build creates the `chip8` executable and rebuilds the local `libft` library
when needed. Other targets are `make clean`, `make fclean`, and `make re`.

Pass exactly one ROM file. The emulator exits if the ROM is missing, unreadable,
or larger than 3584 bytes, or if SDL cannot initialize video or audio or open an
audio device (a working playback device is required).

Other examples: `roms/examples/TETRIS`, `roms/misc/dinorun.ch8`, and
`roms/chip8-test-suite/1-chip8-logo.ch8`.

## Controls

```text
CHIP-8:  1 2 3 C       Keyboard:  1 2 3 4
         4 5 6 D                  Q W E R
         7 8 9 E                  A S D F
         A 0 B F                  Z X C V
```

The mapping uses physical key positions (SDL scancodes), so it works the same
on AZERTY, QWERTZ, and other layouts.

| Key | Action |
| --- | --- |
| `Esc` | Quit |
| `Space` or `P` | Pause or resume |
| `M` | Mute or unmute the beep |
| `+` / `-` | Change the instruction rate by 60 ips |
| `0` | Reset the instruction rate to 720 ips |

The same controls are shown at the bottom of the window. Pausing or muting
silences the beep; `M` mutes without pausing emulation.

## ROMs

The `roms/` directory contains `examples/`, `chip8-test-suite/`, `misc/`, and
`octojam/` (title screens `octojam1title.ch8` through `octojam10title.ch8`).
Some bundled ROMs were written for CHIP-48 or SCHIP and are kept only as
compatibility references (for example, `roms/examples/BLINKY`).

Run the test suite in numeric order: `1-chip8-logo.ch8`, `2-ibm-logo.ch8`,
`3-corax+.ch8`, `4-flags.ch8`, `5-quirks.ch8`, `6-keypad.ch8`, and
`7-beep.ch8`. The quirks ROM reports the chosen behavior; the beep ROM
produces audible output.

![CHIP-8 test-suite ROM results](resources/chip8-test-suite-results.gif)

## Compatibility

This emulator targets classic CHIP-8 and uses the choices below for ambiguous
or implementation-defined instructions. ROMs written for CHIP-48 or SCHIP may
not run correctly.

| Behavior | This emulator |
| --- | --- |
| `8xy6` / `8xyE` | `Vx = Vy >> 1` / `Vx = Vy << 1`; `VF` receives the shifted-out bit (COSMAC-style) |
| `Bnnn` | `PC = nnn + V0` (COSMAC-style) |
| `Fx55` / `Fx65` | `I` advances by `X + 1` and is normalized to 12 bits afterward (COSMAC-style) |
| `8xy1` / `8xy2` / `8xy3` | `VF` is set to `0` (deterministic choice; the VIP leaves it undefined) |
| `Dxyn` | Coordinates wrap; drawing is clipped at the edges |
| Extensions | CHIP-8 only; no CHIP-48/SCHIP/XO-CHIP |

## Project Structure

`srcs/` contains `main.c`, `cycle.c`, `parser.c`, `display.c`, `input.c`,
`audio.c`, the `opcodes*.c` handlers, and `chip8.h`. `libft/` is the local C
support library; `roms/` and `resources/` hold ROMs and development notes.

See [resources/README.md](resources/README.md) for the development diary and
detailed implementation notes.

## Implementation Notes

- ROM bytes are loaded at `0x200`; the 80-byte font set is stored at
  `0x050`-`0x09F`.
- Delay and sound timers are decremented at 60 Hz; audio starts on the next
  tick after `Fx18` sets the sound timer.
- The sound timer drives a 440 Hz square wave at 44.1 kHz, mono S16.
- Sprites XOR their pixels onto the display and set `VF` on a collision.
- Keyboard key-down state is sampled once per frame, after SDL events.
- The window is a fixed-size, borderless 1056x544 SDL window (1024x512 pixel
  grid plus 16 px margins).
- Compile-time settings in `srcs/chip8.h`: `DEBUG_MODE`, `PIXEL_SIZE`,
  `INSTRUCTION_PER_SEC`, `SAMPLE_RATE`, `BEEP_FREQ`, `BEEP_VOLUME`.

## Known Limitations

- `0NNN` machine-code routines are ignored.
- Unsupported `8xyN` and `FxNN` variants print a diagnostic; other unrecognized
  opcodes are silently ignored.
- Audio has a fixed 440 Hz frequency and volume.
- The current instruction rate is not displayed.
- The `+` shortcut is unavailable on layouts where `+` requires `Shift`; the
  keypad `+`/`-` keys are not mapped.

## References

- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- [Cowgod's CHIP-8 Technical Reference v1.0](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Timendus CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)
- [CHIP-8 extensions and compatibility guide](https://chip8.gulrak.net/)
- [COSMAC VIP Instruction Manual (1978)](https://archive.org/details/bitsavers_rcacosmacCManual1978_6956559)
- [Learn Emulation with CHIP-8!](https://www.youtube.com/watch?v=7HVXBzsujyc)
