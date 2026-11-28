#define NCURSES_WIDECHAR 1
#include "debug.h"
#include "disp.h"
#include "emu.h"
#include "layout.h"
#include "mach.h"
#include "ncurses.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#define MODE_RUNNING 0
#define MODE_STOPPED 1
#define change_mode() (mode = 1 - mode)

int main(int argc, char *argv[]) {
	DEBUG_PRINT("Debug printing activated\n");

	if (argc < 2) {
		fprintf(stderr, "Usage: r8emu <PATH-TO-ROM>\n");
		exit(EXIT_FAILURE);
	}

	mach_t *m = NULL;

	if ((m = create_m()) == NULL) {
		fprintf(stderr, "Creating machine state failed\n");
		exit(EXIT_FAILURE);
	}

	if (fload_m(m, argv[1]) != 0) {
		fprintf(stderr, "Loading ROM failed\n");
		exit(EXIT_FAILURE);
	}

	if (init_curses() != 0) {
		fprintf(stderr, "ncurses initialization failed\n");
		endwin();
		exit(EXIT_FAILURE);
	}

	if (build_layout() != 0) {
		fprintf(stderr, "Initializing layout failed\n");
		endwin();
		exit(EXIT_FAILURE);
	}

	int mode = MODE_RUNNING;
	int delay = 50; // ms
	int ch;

	timeout(delay);

	while ((ch = getch()) != 'q') {
		if (ch == KEY_RESIZE && build_layout() != 0) {
			fprintf(stderr, "Initializing layout failed\n");
			endwin();
			exit(EXIT_FAILURE);
		}
		if (ch == 'x')
			change_mode();
		if (mode == MODE_RUNNING) {
			step(m);
		}
		update_layout(m);
	}

	destroy_m(m);
	destroy_layout();
	endwin();

	return EXIT_SUCCESS;
}