# r8emu: TODO

## Notes

CHIP8 Addressed are 16B long, but only 12B are ever used (2^12=4096, which is the max mem size), so can be represented with 3 hex bits, e.g. 0x000-0xFFF.

CHIP-8 is Big-Endian. x86 systems are Little-Endian.

Any register can be used. `VF` is used as a flag by convention, but this is not enforced.

The special register `I` is used in memory operations.

Stack must guarantee space for 12 subroutine calls: i.e. stack must be greater than 24B in size.

## Todo

- [x] Fetch
- [x] Decode
- [x] Execute

----- IBM ROM

- [x] Timers
- [x] Keyboard input
- [ ] Error logging
- [ ] More debug features e.g. register contents
- [ ] Disassembler should show more semantics
- [x] More keybinds -> e.g. single step in debug mode
- [x] Disable sideview for gameplay
- [x] Color options
- [x] Some way to change speed
- [ ] github actions build check
- [ ] perf check

## Improvements

- [ ] Memory optimization: Display requires one bit per display pixel, currently uses `uint8_t`.
- [ ] Memory optimization: The last 352B (after 0x69F) are not supposed to be used by ch8 programs: currently unused by emu
- [ ] Memory optimization: Much of 0x000-0x200 is not used (only font), and could be used by emu
- [ ] Should likely make using the memory inside the machine an option (to maximize compatibility with programs that incorrectly do use it)
- [ ] Code quality: The stack is only used for 16 bit addresses, so it can be changed from uint8_t to uint16_t
