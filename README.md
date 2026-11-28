# r8: CHIP8 Emulator

Because why wouldn't the world need yet another CHIP8 Emulator?

## Build

Requires [`ncurses`](https://invisible-island.net/ncurses/). to build the emulator, run:

```
make
```

### Build Options

By default, `CHIP-48`/`SUPER-CHIP` behaviour of ambiguous `CHIP-8` functions is used. Original `CHIP-8` ROMs should be comptaible. To instead use the original COSMAC-VIP `CHIP-8` semantics, run:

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

Emulation centers around a machine state struct [`mach_t`](./lib/mach.h).
At each step:

1. The emulator [`emu.c](./lib/emu.c) updates the machine state
2. The terminal interface draws the display buffer of the machine state

## References

- [CHIP-8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference)
- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- [Xorshift](https://en.wikipedia.org/wiki/Xorshift)
- [Makefile Tutorial](https://makefiletutorial.com/)
- [Beej's Quick Guide to GDB](https://beej.us/guide/bggdb/)
