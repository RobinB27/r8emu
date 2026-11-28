#ifndef R8_DISASM
#define R8_DISASM

#include "instr.h"
#include "mach.h"
#include "queue.h"

// Should be uneven
#define INSTR_QUEUE_SIZE 9

DEFINE_QUEUE(instr_queue_t, instr_t)

static inline uint16_t swap_bytes(uint16_t word) {
	return (uint16_t)((word >> 8) | (word << 8));
}

void jump_instr_queue(mach_t *m, int address);
void inc_instr_queue(mach_t *m);
const instr_queue_t *get_instr_queue(void);

#endif