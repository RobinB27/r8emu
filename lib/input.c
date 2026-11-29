#include "input.h"
#include <stdint.h>

// Indices of `input_t` (CH8 key value) -> corresponding character (CH8)
const char keymap[KEY_COUNT] = {'0', '1', '2', '3', '4', '5', '6', '7',
                                '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

// character (CH8) -> index of `input_t` (CH8 key value)
const uint8_t key_index[128] = {
    ['0'] = 0x0, ['1'] = 0x1, ['2'] = 0x2, ['3'] = 0x3,
    ['4'] = 0x4, ['5'] = 0x5, ['6'] = 0x6, ['7'] = 0x7,
    ['8'] = 0x8, ['9'] = 0x9, ['A'] = 0xA, ['B'] = 0xB,
    ['C'] = 0xC, ['D'] = 0xD, ['E'] = 0xE, ['F'] = 0xF,
};

// character (QWERTY) -> character (CH8)
const char qwerty_map[128] = {
    ['1'] = '1', ['2'] = '2', ['3'] = '3', ['4'] = 'C',
    ['q'] = '4', ['w'] = '5', ['e'] = '6', ['r'] = 'D',
    ['a'] = '7', ['s'] = '8', ['d'] = '9', ['f'] = 'E',
    ['z'] = 'A', ['x'] = '0', ['c'] = 'B', ['v'] = 'F',
};