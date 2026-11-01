#include "u8_rand.h"
#include <stdint.h>

static uint32_t buf = 0x4a334d5c;
static uint8_t i = 4;

static void xorshift32(void) {
	uint32_t x = buf;
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	buf = x;
}

uint8_t rand_u8(void) {
	if (i == 4) {
		xorshift32();
		i = 0;
	}
	return (uint8_t)(buf >> ((i++) * 8u));
}