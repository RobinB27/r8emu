# r8: CHIP8 Emulator

Because why wouldn't the world need yet another CHIP8 Emulator?

See [`TODO.md`](TODO.md) for progress & improvements.

## Build

Use the `Makefile`, run:

```
make
```

to build the entire project. To remove all build files run `make clean`.

## Development

Debug printing can be enabled by setting `DEBUG` when building:

```
make DEBUG=1
```

### Formatting

Use [`clang-format`](https://clang.llvm.org/docs/ClangFormat.html). To format everything, run:

```
./format.sh
```

## Acknowledgements

While making this, I found these resources particularly helpful:

- [CHIP-8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference) (Matthew Mikolay)
- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/) (Tobias V. I. Langhoff)
- [Makefile Tutorial](https://makefiletutorial.com/) (Chase Lambert)
- [Beej's Quick Guide to GDB](https://beej.us/guide/bggdb/) (Brian "Beej Jorgensen" Hall)
