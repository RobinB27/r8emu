#include "debug.h"
#include "mach.h"
#include "ncurses.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	DEBUG_PRINT("Debug printing activated\n");

	if (argc < 2) {
		fprintf(stderr, "Usage:\n\t$ r8emu <path-to-rom>\n");
		exit(EXIT_FAILURE);
	}

	mach *m = create_m();
	DEBUG_PRINT("Successfuly created Machine State\n");

	if (fload_m(m, argv[1]) != 0)
		fprintf(stderr, "Error\n");
	DEBUG_PRINT("Successfuly loaded ROM file\n");

	int ch;

	initscr();
	cbreak();
	keypad(stdscr, TRUE);
	noecho();

	printw("Press up to exit");
	refresh();
	while ((ch = getch()) != KEY_UP)
		;

	endwin();

	destroy_m(m);
	return EXIT_SUCCESS;
}