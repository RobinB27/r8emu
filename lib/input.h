#ifndef R8_INPUT_H
#define R8_INPUT_H

#include <ctype.h>
#include <stdint.h>

/*
    The way input is handled is a little tricky:
    `input_t` always uses the CHIP-8 keys, so
    the emulator code always sees the same keys.

    For keyboard input however, I'm collecting
    the top-left QWERTY keys to mimic the "keypad"
    on the real hardware CHIP8.

    The conversion is done by abusing ASCII codes
    as array indexes with some constant arrays in
    `input.c`. They're outside the header file so
    they're not copied everywhere. The functions are
    here, so those can be inlined.
*/

#define KEY_COUNT 16
#define KEY_PRESS_FRAMES 5

extern const char keymap[KEY_COUNT];
extern const char qwerty_keymap[KEY_COUNT];
extern const uint8_t key_index[128];
extern const char qwerty_map[128];
extern const uint8_t keypad_layout[KEY_COUNT];

typedef int input_t[KEY_COUNT];

static inline int qwerty_to_ch8(int ch) {
	ch = tolower(ch);
	if (ch < 0 || ch >= 128)
		return -1;
	return qwerty_map[ch] == 0 ? -1 : qwerty_map[ch];
}

static inline int index_to_ch8(int i) {
	if (i < 0 || i >= KEY_COUNT)
		return -1;
	return keymap[i];
}

static inline int index_to_qwerty(int i) {
	if (i < 0 || i >= KEY_COUNT)
		return -1;
	return qwerty_keymap[i];
}

/**
    Returns the index in `input_t` for
    the given key, or -1 if invalid.
*/
static inline int lookup_key(int key) {
	if (key < 0 || key >= 128)
		return -1;
	int ch = toupper(key);
	// verify it's a real key by checking if the index matches
	return keymap[key_index[ch]] == ch ? key_index[ch] : -1;
}

/**
    Decrement each key's input timer.
*/
static inline void input_update(input_t buf) {
	for (int i = 0; i < KEY_COUNT; i++)
		buf[i] = buf[i] > 0 ? buf[i] - 1 : buf[i];
}

/**
    Log a keypress (QWERTY) by setting its
    hold timer to a fixed value.
*/
static inline int input_log_press(input_t buf, int ch) {
	int key = lookup_key(qwerty_to_ch8(ch));
	if (key == -1)
		return -1;
	buf[key] = KEY_PRESS_FRAMES;
	return 0;
}

/**
    Returns 1 if `ch` is pressed, 0
    if not and -1 if `ch` is invalid.
*/
static inline int input_is_pressed(input_t buf, int ch) {
	int key = lookup_key(ch);
	if (key == -1)
		return -1;
	return (buf[key] > 0);
}

/**
    Returns 1 if no key is pressed,
    0 if at least one is pressed.
*/
static inline int input_none_pressed(input_t buf) {
	for (int i = 0; i < KEY_COUNT; i++)
		if (buf[i] != 0)
			return 0;
	return 1;
}

/**
    return the lowest index of a key pressed, -1
    if no key is pressed.
*/
static inline int input_lowest_pressed(input_t buf) {
	for (int i = 0; i < KEY_COUNT; i++)
		if (buf[i] != 0)
			return i;
	return -1;
}

#endif