#include "mach.h"
#include "debug.h"
#include "font.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int init_m(mach *m) {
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

	for (int i = 0; i < REG_COUNT; i++)
		m->V[i] = 0x0;

	return 0;
}

void destroy_m(mach *m) {
	if (m == NULL)
		return;

	free(m->mem);
	free(m->stack);
	free(m->disp);
	free(m);
}

mach *create_m(void) {
	mach *m = calloc(1, sizeof(mach));
	if (m == NULL)
		return NULL;

	if (init_m(m) != 0) {
		destroy_m(m);
		DEBUG_PRINT("Machine State creation failed\n");
		return NULL;
	}

	return m;
}

int load_m(mach *m, FILE *f) {
	if (f == NULL) {
		DEBUG_PRINT("load_m received NULL as FILE*\n");
		return 0;
	}

	size_t capacity = sizeof(*m->mem) - START;

#ifdef DEBUG
	size_t count = fread(*m->mem + START, 1, capacity, f);
#else
	fread(*m->mem + START, 1, capacity, f);
#endif

	if (ferror(f) != 0) {
		// If reading failed, mach state may be corrupted -> abort
		perror("fread");
		fprintf(
		    stderr,
		    "Error while readin ROM file. Maybe it's too big for memory.\n");
		exit(1);
	}

	DEBUG_PRINT("Successfuly read ROM into memory.\n\tUsed:\t%d\n\tFree:\t%d",
	            count, capacity - count);

	return 0;
}

int fload_m(mach *m, char *path) {
	FILE *f = fopen(path, "rb");
	if (f == NULL) {
		perror("fopen");
		return -1;
	}
	return load_m(m, f);
}
