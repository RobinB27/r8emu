#ifndef R8_MACH_H
#define R8_MACH_H

#include "input.h"
#include "instr.h"
#include <stdint.h>
#include <stdio.h>

#define MEM_SIZE 4096
#define REG_COUNT 16
#define STACK_SIZE 64

#define DISP_W 64
#define DISP_H 32

#define START 0x200
#define END 0x69F

typedef struct {
	uint16_t PC;
	uint16_t I;
	uint8_t V[REG_COUNT];

	// Pseudo-registers: stack pointer, scratch space
	uint16_t SP;
	uint16_t SC;

	uint8_t delay;
	uint8_t sound;

	input_t input;

	uint8_t (*disp)[DISP_H][DISP_W];

	uint8_t (*stack)[STACK_SIZE];
	uint8_t (*mem)[MEM_SIZE];
} mach_t;

#define FIELD(base, mask, shift) (((base) & (mask)) >> (shift))

#define VX(m, ins) ((m)->V[FIELD(ins, M_X, 0x8u)])
#define VY(m, ins) ((m)->V[FIELD(ins, M_Y, 0x4u)])
#define I_NNN(ins) ((ins) & M_NNN)
#define I_NN(ins) ((ins) & M_NN)
#define I_N(ins) ((ins) & M_N)

int init_m(mach_t *m);
void destroy_m(mach_t *m);
mach_t *create_m(void);
int load_m(mach_t *m, FILE *f);
int fload_m(mach_t *m, char *path);

#endif