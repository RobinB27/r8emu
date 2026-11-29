# r8: CHIP8 Terminal Emulator

Because why wouldn't the world need yet another CHIP8 Emulator?

## Build

Requires a POSIX-compliant environment & ISO C99 compiler.

Requires [`ncurses`](https://invisible-island.net/ncurses/). to build the emulator, run:

```
make
```

### Build Options

By default, `CHIP-48`/`SUPER-CHIP` behaviour of ambiguous `CHIP-8` functions is used. Original `CHIP-8` ROMs should be comptaible. To instead use the original COSMAC-VIP `CHIP-8` semantics, build with:

```
make COMPAT=1
```

See [`emu.c`](/lib/emu.c) for the exact differences, or [this guide](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/#8xy4-add).

## Development

Debug logging can be enabled when building:

```
make DEBUG=1
```

Sanitizers can be enabled seperately:

```
make SANITIZE=1
```

You may need to install `libasan` and `libubsan`.

### Formatting

Use [`clang-format`](https://clang.llvm.org/docs/ClangFormat.html). To format everything, run:

```
./format.sh
```

### Architecture

Emulation centers around a machine state struct [`mach_t`](./lib/mach.h), which is passed around to several services.
At each step:

1. The emulator updates the machine state by executing a single instruction. ([`emu.c`](./lib/emu.c))
2. The terminal interface draws the display buffer of the machine state. ([`disp.c`](./lib/disp.c))
3. The disassembler displays the instructions in human-readable format, if enabled ([`disasm.c`](./lib/disasm.c))

This loop happens either in real time, or by single stepping through instructions in debug mode.

```
├── lib
│   ├── debug.h     # Macros for debugging
│   ├── disasm.c    # Parses instructions into human-readable format
│   ├── disasm.h
│   ├── disp.c      # Display logic for windows
│   ├── disp.h
│   ├── emu.c       # Core emulator logic
│   ├── emu.h
│   ├── font.c      # CHIP-8 font
│   ├── font.h
│   ├── input.h     # Input handling
│   ├── instr.c     # Symbolic constants for opcodes
│   ├── instr.h
│   ├── layout.c    # Dynamic layout for TUI
│   ├── layout.h
│   ├── mach.c      # Machine state definition & lifecycle
│   ├── mach.h
│   ├── main.c      # Program entry & event loop
│   ├── queue.h     # Generic circular buffer queue
│   ├── u8_rand.c   # XORShift random number generator
│   └── u8_rand.h
├── format.sh
└── Makefile
```

## Attribution

The ROM files in [`/roms`](./roms/) are licensed as CC-0 and taken from the [CHIP-8 Archive](https://johnearnest.github.io/chip8Archive/).

## References

- Cowgod's Chip-8 Technical Reference
- [CHIP-8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference)
- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- [Xorshift (Wikipedia)](https://en.wikipedia.org/wiki/Xorshift)
- [Makefile Tutorial](https://makefiletutorial.com/)
- [Beej's Quick Guide to GDB](https://beej.us/guide/bggdb/)
