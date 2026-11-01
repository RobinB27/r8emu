# r8: CHIP8 Emulator

Because why wouldn't the world need yet another CHIP8 Emulator?

See [`TODO.md`](TODO.md) for progress & improvements.

## Build

Requires [`ncurses`](https://invisible-island.net/ncurses/). to build the emulator, run:

```
make
```

To remove all build files run `make clean`.

### Build Options

By default, CHIP-48/SUPER-CHIP behaviour of ambiguous CHIP-8 functions is used. Original CHIP-8 ROMs should be comptaible. To instead use the original COSMAC-VIP CHIP-8 semantics, run:

```
make COMPAT=1
```

See [`emu.c`](/lib/emu.c) for the exact differences, or [this guide](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/#8xy4-add).

### Installing ncurses (Linux)

On Debian/Ubuntu:

```
sudo apt install libncurses-dev
```

On Fedora/CentOS/RHEL:

```
sudo dnf install ncurses-devel
```

## Development

Debug logging can be enabled when building:

```
make DEBUG=1
```

### Formatting

Use [`clang-format`](https://clang.llvm.org/docs/ClangFormat.html). To format everything, run:

```
./format.sh
```

## Acknowledgements

These resources were particularly helpful:

- [CHIP-8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference) (Matthew Mikolay)
- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/) (Tobias V. I. Langhoff)
- [Xorshift](https://en.wikipedia.org/wiki/Xorshift) (Wikipedia)
- [Makefile Tutorial](https://makefiletutorial.com/) (Chase Lambert)
- [Beej's Quick Guide to GDB](https://beej.us/guide/bggdb/) (Brian "Beej Jorgensen" Hall)
