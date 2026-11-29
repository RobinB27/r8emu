#include "input.h"
#include <bits/time.h>
#include <stdint.h>
#define NCURSES_WIDECHAR 1
#include "debug.h"
#include "disp.h"
#include "emu.h"
#include "layout.h"
#include "mach.h"
#include "ncurses.h"
#include "util.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EMU_FPS 60

#define TIMEOUT_NONBLOCKING 0

static int loop_mode = MODE_RUNNING;
static int emu_mode = MODE_RUNNING;

#define KEY_ESC 27

/**
    Poll & process keyboard input. This is part
    of the main event loop.

    returns -1 if loop should exit.
*/
static inline int loop_get_input(mach_t *m) {
	// There may be many signals per iteration
	// e.g. on terminal resize
	int ch, resized = 0;
	while ((ch = getch()) != ERR) {
		// Keypad input (gameplay)
		if (qwerty_to_ch8(ch) != -1) {
			input_log_press(m->input, ch);
			continue;
		}

		// Other input (emulator)
		switch (ch) {
		case KEY_ESC:
			return -1;
		case 'p':
			change_mode(emu_mode);
			break;
		case KEY_RESIZE:
			resized = 1;
			break;
		case KEY_DOWN:
			if (emu_mode == MODE_RUNNING)
				break;
			step(m);
			break;
		default:
			break;
		}
	}

	// Rebuild only once
	if (resized && build_layout() != 0) {
		endwin();
		fprintf(stderr, "initializing layout failed\n");
		exit(EXIT_FAILURE);
	}

	return 0;
}

/**
    Cleanup code for the main event loop.
*/
static inline void loop_cleanup(mach_t *m) {
	destroy_m(m);
	destroy_layout();
	endwin();
}

int main(int argc, char *argv[]) {
	DEBUG_PRINT("Debug logging activated\n");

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
		endwin();
		fprintf(stderr, "ncurses initialization failed\n");
		exit(EXIT_FAILURE);
	}

	if (build_layout() != 0) {
		endwin();
		fprintf(stderr, "Initializing layout failed\n");
		exit(EXIT_FAILURE);
	}

	struct timespec start, end;
	const int64_t frame_ns = NS_PER_SECOND / EMU_FPS;
	const int64_t instr_per_frame = 40;

	timeout(TIMEOUT_NONBLOCKING);

	while (loop_mode == MODE_RUNNING) {
		clock_gettime(CLOCK_MONOTONIC, &start);

		if (loop_get_input(m) == -1)
			break;
		input_update(m->input);

		if (emu_mode == MODE_RUNNING) {
			tick_timers(m);
			for (int i = 0; i < instr_per_frame; i++)
				step(m);
		}
		update_layout(m, emu_mode);

		clock_gettime(CLOCK_MONOTONIC, &end);
		int64_t remaining_ns = frame_ns - ns_between(start, end);

		if (remaining_ns > 0) {
			struct timespec delay = {.tv_sec = remaining_ns / NS_PER_SECOND,
			                         .tv_nsec = remaining_ns % NS_PER_SECOND};
			nanosleep(&delay, NULL);
		}
	}

	loop_cleanup(m);
	return EXIT_SUCCESS;
}