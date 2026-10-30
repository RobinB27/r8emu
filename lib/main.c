#include "debug.h"
#include "mach.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	DEBUG_PRINT("Debug printing activated");

	mach *m = create_m();
	printf("Successfuly created Machine State\n");

	if (argc < 2) {
		fprintf(stderr, "Provide a ROM file path\n");
		exit(EXIT_FAILURE);
	}

	if (fload_m(m, argv[1]) != 0)
		fprintf(stderr, "Error\n");

	destroy_m(m);
	return EXIT_SUCCESS;
}