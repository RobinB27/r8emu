<p align="center">
  <img src="images/demo.gif" alt="Demo">
</p>

# r8: CHIP8 Terminal Emulator

Because why wouldn't the world need yet another CHIP8 Emulator?

Passes all testing ROMs from the [CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite/tree/main?tab=readme-ov-file), e.g. the Corrax+ testing ROM.

## Usage

Requires a POSIX-compliant environment, e.g. Linux or MacOS.

[Build from source](#build) or use the [included binary](/build/r8emu). Either way, run with:

```sh
./build/r8emu <PATH-TO-ROM>
```

Some CC-0 licensed ROM files are included in [`/roms`](/roms/) to use. See [Attribution](#attribution).

### CHIP-8 Controls

The controls are mapped to the top-left QWERTY keyboard, mimicing the keypad CHIP-8 expects.

```
     Keyboard                CHIP-8
┌───┬───┬───┬───┐      ┌───┬───┬───┬───┐
│ 1 │ 2 │ 3 │ 4 │      │ 1 │ 2 │ 3 │ C │
├───┼───┼───┼───┤      ├───┼───┼───┼───┤
│ Q │ W │ E │ R │      │ 4 │ 5 │ 6 │ D │
├───┼───┼───┼───┤ ──▶ ├───┼───┼───┼───┤
│ A │ S │ D │ F │      │ 7 │ 8 │ 9 │ E │
├───┼───┼───┼───┤      ├───┼───┼───┼───┤
│ Z │ X │ C │ V │      │ A │ 0 │ B │ F │
└───┴───┴───┴───┘      └───┴───┴───┴───┘
```

### Emulator Controls

To use emulator-specific features use:

- `ESC` to quit.
- `p` to pause & show the ROM disassembler.
- `Arrow-Down` to single-step through instructions.
- `+` and `-` to change game speed (instructions per frame).
- `Tab` to change the color scheme.

## Build

Requires a POSIX-compliant environment & ISO C99 compiler, e.g. gcc or clang.

Requires [`ncurses`](https://invisible-island.net/ncurses/). to build the emulator, run:

```sh
make
```

### Build Options

By default, `CHIP-48`/`SUPER-CHIP` behaviour of ambiguous `CHIP-8` functions is used. Most original `CHIP-8` ROMs should be compatible. To instead use the original COSMAC-VIP `CHIP-8` semantics, build with:

```sh
make COMPAT=1
```

See [`emu.c`](/lib/emu.c) for the exact differences, or [this guide](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/#8xy4-add).

## Development

Debug logging can be enabled when building:

```sh
make DEBUG=1
```

Sanitizers can be enabled separately:

```sh
make SANITIZE=1
```

You may need to install `libasan` and `libubsan`.

### Formatting

Use [`clang-format`](https://clang.llvm.org/docs/ClangFormat.html). To format everything, run:

```sh
./format.sh
```

### Architecture

Emulation centers around a machine state struct [`mach_t`](./lib/mach.h), which is passed around to several services.
At each step:

1. The emulator updates the machine state by executing a single instruction. ([`emu.c`](./lib/emu.c))
2. The terminal interface draws the display buffer of the machine state. ([`disp.c`](./lib/disp.c))
3. The disassembler parses instructions into a human-readable format, if enabled. (also [`disp.c`](./lib/disp.c))

This loop happens either in real time, or by single stepping through instructions in debug mode.

## Attribution

The ROM files in [`/roms`](./roms/) are licensed as CC-0 and taken from the [CHIP-8 Archive](https://johnearnest.github.io/chip8Archive/). The ROMS from the [CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite/tree/main?tab=readme-ov-file) were used for testing, but aren't included.

## References

- Cowgod's Chip-8 Technical Reference
- [CHIP-8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference)
- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- [CHIP-8 Testing Suite](https://github.com/Timendus/chip8-test-suite/tree/main?tab=readme-ov-file)
- [Xorshift (Wikipedia)](https://en.wikipedia.org/wiki/Xorshift)
- [Makefile Tutorial](https://makefiletutorial.com/)
- [Beej's Quick Guide to GDB](https://beej.us/guide/bggdb/)
