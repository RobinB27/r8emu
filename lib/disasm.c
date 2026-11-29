#include "disasm.h"
#include "emu.h"
#include "mach.h"
#include <stdint.h>
#include <string.h>

static uint16_t instr_address = 0u;
static uint16_t instr_arr[INSTR_QUEUE_SIZE];
static instr_queue_t instr_queue = {0};

// How far ahead/behind to look
const int width = INSTR_QUEUE_SIZE / 2;

static void init_instr_queue() {
	memset(instr_arr, 0u, sizeof(instr_arr));
	instr_queue_t_init(&instr_queue, instr_arr, INSTR_QUEUE_SIZE);
}

/**
    sets `instr_address` to given `address`
    and rebuilds the instruction queue.
*/
void jump_instr_queue(mach_t *m, int address) {
	instr_address = address;
	init_instr_queue();

	for (int i = address - 2 * width; i < address + 2 * width + 2; i += 2) {
		uint16_t ins = INSTR_NONE;
		if (i >= 0 && i <= END)
			ins = fetch(m, i);

		instr_queue_t_push(&instr_queue, ins);
	}
}

/**
    Increments `instr_address` and moves the
    instruction queue forward by one step.
*/
void inc_instr_queue(mach_t *m) {
	instr_address += 2;
	uint16_t ins = fetch(m, instr_address + 2 * width);
	instr_queue_t_push(&instr_queue, ins);
}

const instr_queue_t *get_instr_queue(void) { return &instr_queue; }