#ifndef R8_MACH_H
#define R8_MACH_H

#include "input.h"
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
	uint16_t V[REG_COUNT];

	// Pseudo-register: stack pointer
	uint16_t SP;

	uint8_t delay;
	uint8_t sound;

	input_t input;

	uint8_t (*disp)[DISP_H][DISP_W];

	uint8_t (*stack)[STACK_SIZE];
	uint8_t (*mem)[MEM_SIZE];
} mach;

int init_m(mach *m);
void destroy_m(mach *m);
mach *create_m(void);
int load_m(mach *m, FILE *f);
int fload_m(mach *m, char *path);

#endif