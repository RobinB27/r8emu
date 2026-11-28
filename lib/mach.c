#include "mach.h"
#include "debug.h"
#include "disasm.h"
#include "font.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int init_m(mach_t *m) {
	m->mem = calloc(1, sizeof(*m->mem));
	if (m->mem == NULL)
		return -1;

	for (int i = 0; i < FONT_SIZE; i++)
		(*m->mem)[FONT_START + i] = FONT[i];

	m->stack = calloc(1, sizeof(*m->stack));
	if (m->stack == NULL)
		return -1;

	m->disp = calloc(1, sizeof(*m->disp));
	if (m->disp == NULL)
		return -1;

	m->PC = START;
	m->I = 0x0;
	m->SP = 0x0;
	m->SC = 0x0;

	for (int i = 0; i < REG_COUNT; i++)
		m->V[i] = 0x0;

	jump_instr_queue(m, m->PC);

	return 0;
}

void destroy_m(mach_t *m) {
	if (m == NULL)
		return;

	free(m->mem);
	free(m->stack);
	free(m->disp);
	free(m);
}

mach_t *create_m(void) {
	mach_t *m = calloc(1, sizeof(mach_t));
	if (m == NULL)
		return NULL;

	if (init_m(m) != 0) {
		destroy_m(m);
		DEBUG_PRINT("Machine State creation failed\n");
		return NULL;
	}

	return m;
}

int load_m(mach_t *m, FILE *f) {
	if (f == NULL) {
		DEBUG_PRINT("load_m got NULL as FILE*\n");
		return EXIT_FAILURE;
	}

	size_t capacity = sizeof(*m->mem) - START;
	size_t count = fread(*m->mem + START, 1, capacity, f);

	if (ferror(f) != 0 || count == 0) {
		// If reading failed, mach state may be corrupted -> abort
		perror("fread");
		fprintf(stderr,
		        "Couldn't read ROM file. Maybe it's too big for memory.\n");
		exit(EXIT_FAILURE);
	}

	DEBUG_PRINT(
	    "Successfuly read ROM into memory.\n\tUsed:\t%lu\tB\n\tFree:\t%ld\tB\n",
	    count, capacity - count);

	return EXIT_SUCCESS;
}

int fload_m(mach_t *m, char *path) {
	FILE *f = fopen(path, "rb");
	if (f == NULL) {
		perror("fopen");
		return EXIT_FAILURE;
	}
	return load_m(m, f);
}
