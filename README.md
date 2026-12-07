# CHIP-8 Emulator

A CHIP-8 interpreter written in C, with a 64x32 monochrome display rendered
through SDL2. It loads binary CHIP-8 ROMs, executes their instructions, and
provides a 16-key hexadecimal keypad, a 60 Hz timer loop, and a square-wave
beep for the sound timer.

A short gameplay capture of the bundled DinoRun ROM, including a jump with `W`:

![DinoRun gameplay with W-key jump](resources/dinorun-gameplay.gif)

**Target variant:** classic CHIP-8 for the COSMAC VIP (Joseph Weisbecker, 1977).
See [Compatibility](#compatibility) for the behavior chosen for ambiguous
opcodes.

The virtual machine has the following characteristics:

- 4 KiB of RAM
- 16 8-bit registers, `V0` through `VF`
- A 12-bit index register (`I`)
- A 16-entry stack
- A 64x32 pixel display
- A 16-key hexadecimal keypad
- Delay and sound timers, with an audible square-wave beep
- Built-in font data for hexadecimal characters

## Features

- Fetch, decode, and execute cycle using an opcode dispatch table
- ROM loading with size validation
- CHIP-8 CPU instructions for arithmetic, flow control, drawing, keypad input,
  timers, memory, and random values
- Green-phosphor-style SDL2 graphics
- SDL2 keyboard input
- SDL2 audio output: a 440 Hz square-wave beep driven by the sound timer,
  muted or unmuted with `M`
- Adjustable instruction rate (default 720 instructions per second; `+`/`-`
  change it, `0` resets) and 60 Hz timer updates
- Bundled example ROMs and Timendus CHIP-8 test ROMs
- Compile-time opcode tracing via `DEBUG_MODE` in `srcs/chip8.h` (set to `1`
  and rebuild; disabled by default)

## Requirements

The emulator requires a C compiler and the following libraries:

- SDL2
- SDL2_gfx
- A POSIX-compatible build environment and `make`

A working audio playback device is required at runtime; the emulator exits if
SDL cannot open one.

On Debian or Ubuntu, install the build dependencies with:

```sh
sudo apt install build-essential libsdl2-dev libsdl2-gfx-dev
```

## Build

From the repository root:

```sh
make
```

The build creates the `chip8` executable and rebuilds the local `libft`
library when needed.

Useful Makefile targets:

```sh
make            # Build the emulator
make clean      # Remove object files
make fclean     # Remove object files and the executable
make re         # Rebuild from scratch
```

## Run

Pass exactly one ROM file to the executable:

```sh
./chip8 roms/examples/PONG
```

The emulator reports an error and exits if no ROM is provided, the ROM cannot
be opened or read, or it is larger than 3584 bytes. It also exits if SDL cannot
initialize video or audio, or cannot open the audio device.

Other useful ROM examples:

```sh
./chip8 roms/examples/TETRIS
./chip8 roms/misc/dinorun.ch8
./chip8 roms/chip8-test-suite/1-chip8-logo.ch8
```

## Controls

The CHIP-8 keypad is mapped to the physical keys below:

```text
CHIP-8:  1 2 3 C       Keyboard:  1 2 3 4
         4 5 6 D                  Q W E R
         7 8 9 E                  A S D F
         A 0 B F                  Z X C V
```

The mapping uses physical key positions (SDL scancodes), so it works the same
on AZERTY, QWERTZ, and other keyboard layouts.

Additional emulator controls:

| Key | Action |
| --- | --- |
| `Esc` | Quit |
| `Space` or `P` | Pause or resume |
| `M` | Mute or unmute the beep |
| `+` / `-` | Increase or decrease the instruction rate by 60 ips |
| `0` | Reset the instruction rate to 720 ips |

The same controls are shown at the bottom of the window. Pausing or muting
silences the beep; `M` mutes without pausing emulation.

## ROMs

The `roms/` directory contains:

- `roms/examples/`: example CHIP-8 programs
- `roms/chip8-test-suite/`: opcode, graphics, flag, quirk, and keypad tests
- `roms/misc/`: smaller test and miscellaneous ROMs
- `roms/octojam/`: OctoJam title screens (`octojam1title.ch8` through
  `octojam10title.ch8`)

Not all bundled ROMs run correctly on this emulator. Some were written for
CHIP-48 or SCHIP and rely on different quirk behavior (see
[Compatibility](#compatibility)); for example, `roms/examples/BLINKY` expects
in-place shifts and is kept only as a compatibility reference.

Run the test suite in numeric order: `1-chip8-logo.ch8`, `2-ibm-logo.ch8`,
`3-corax+.ch8`, `4-flags.ch8`, `5-quirks.ch8`, `6-keypad.ch8`, and
`7-beep.ch8`. The quirks ROM reports the chosen behavior; the beep ROM
verifies the sound timer and produces an audible beep.

Captures of all seven bundled test ROMs are available here:

![CHIP-8 test-suite ROM results](resources/chip8-test-suite-results.gif)

## Compatibility

This emulator targets classic CHIP-8 and uses the choices below for the
ambiguous or implementation-defined instructions. ROMs written for CHIP-48 or
SCHIP may not run correctly.

| Behavior | This emulator |
| --- | --- |
| `8xy6` / `8xyE` | `Vx = Vy >> 1` / `Vx = Vy << 1`; `VF` receives the shifted-out bit (COSMAC-style) |
| `Bnnn` | `PC = nnn + V0` (COSMAC-style) |
| `Fx55` / `Fx65` | `I` is normalized to 12 bits afterward and is not incremented |
| `8xy1` / `8xy2` / `8xy3` | `VF` is set to `0` |
| `Dxyn` | Coordinates wrap; drawing is clipped at the edges |
| Extensions | CHIP-8 only; no CHIP-48/SCHIP/XO-CHIP |

## Project Structure

```text
srcs/
  main.c             Main loop and emulator initialization
  cycle.c            Fetch-decode-execute cycle and timer updates
  parser.c           Command-line parsing and ROM loading
  display.c          SDL2 window and display rendering
  input.c            SDL events and keypad mapping
  audio.c            SDL2 audio device and square-wave beep
  opcodes.c          Base opcode dispatch and instruction handlers
  opcodes_8xyn.c     8XYN arithmetic and bitwise instructions
  opcodes_fxnn.c     FXNN timer, memory, font, and key instructions
  chip8.h            CHIP-8 state and project declarations
libft/               Local C support library
roms/                Example and test ROM files
resources/           Development diary, implementation notes, and captures
```

See [resources/README.md](resources/README.md) for the development diary and
detailed implementation notes.

## Implementation Notes

- ROM bytes are loaded at memory address `0x200`.
- The 80-byte hexadecimal font set is stored at `0x050` to `0x09F`.
- By default the emulator executes 12 CHIP-8 instructions per 60 Hz frame;
  `+`/`-` adjust this between 3 and 48 (180-2880 instructions per second).
- Timers are decremented at 60 Hz.
- The sound timer drives a 440 Hz square wave at 44.1 kHz, mono S16.
- Audio starts on the next 60 Hz tick after `Fx18` sets the sound timer.
- Sprites XOR their pixels onto the display and set `VF` on a collision.
- Keyboard key-down state is sampled once per frame, after SDL events are
  processed.
- The executable deliberately uses a fixed-size, borderless 1056x544 SDL
  window (1024x512 pixel grid plus 16 px margins).
- Compile-time settings in `srcs/chip8.h` include `DEBUG_MODE` for opcode
  logging, `PIXEL_SIZE` for the display scale, `INSTRUCTION_PER_SEC` for the
  default instruction rate, and `SAMPLE_RATE`, `BEEP_FREQ`, and `BEEP_VOLUME`
  for audio.

## Known Limitations

- `0NNN` machine-code routines are not implemented and are silently ignored.
- CHIP-48/SCHIP/XO-CHIP extensions are not implemented (see
  [Compatibility](#compatibility)).
- Unsupported `8xyN` and `FxNN` variants print a diagnostic and execution
  continues; other unrecognized opcodes are silently ignored.
- ROM files larger than 3584 bytes are rejected.
- Audio is a fixed 440 Hz square wave at a fixed volume; no volume adjustment
  is provided.
- The current instruction rate is not displayed on screen.
- The `+` speed shortcut is unavailable on layouts where `+` requires `Shift`;
  the keypad `+`/`-` keys are not mapped.

## References

- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- [Cowgod's CHIP-8 Technical Reference v1.0](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Timendus CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)
- [CHIP-8 extensions and compatibility guide](https://chip8.gulrak.net/)
- [COSMAC VIP Instruction Manual (1978)](https://archive.org/details/bitsavers_rcacosmacCManual1978_6956559)
- [Learn Emulation with CHIP-8!](https://www.youtube.com/watch?v=7HVXBzsujyc)
