#include "disasm.h"
#include "instr.h"
#include <stdint.h>
#include <stdio.h>
#ifndef NCURSES_WIDECHAR
#define NCURSES_WIDECHAR 1
#endif
#if DEBUG
#include "debug.h"
#include <stdlib.h>
#endif

#include "disp.h"
#include "mach.h"
#include "ncurses.h"
#include <locale.h>

// 0 is reserved
enum { C_BL_EMPTY = 1, C_BL_TOP, C_BL_BOT, C_BL_FULL };

const int COL_BG = COLOR_BLACK;
const int COL_FG = COLOR_WHITE;

int init_curses(void) {
	// Change locale to system locale (likely UTF-8)
	setlocale(LC_ALL, "");
	initscr();
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);

	if (!has_colors()) {
		endwin();
		fprintf(stderr, "R8emu requires terminal with color support\n");
		return -1;
	}

	start_color();
	use_default_colors();
	init_pair(C_BL_EMPTY, COL_BG, COL_BG);
	init_pair(C_BL_BOT, COL_BG, COL_FG);
	init_pair(C_BL_TOP, COL_FG, COL_BG);
	init_pair(C_BL_FULL, COL_FG, COL_FG);

	return 0;
}

/**
    Add a message `title` to the top of the frame
    and a `hint` at the bottom.
*/
void frame(const char *title, const char *hint) {
	erase();
	attron(A_BOLD);
	mvhline(0, 0, ' ', COLS);
	mvprintw(0, 2, "%s", title);
	attroff(A_BOLD);
	mvprintw(LINES - 1, 2, "%s", hint);
}

/**
    Draws display buffer of given machine state to window.
*/
void draw_buf(mach_t *m, WINDOW *win) {
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, "%s", "CHIP-8");

	cchar_t row_buf[DISP_W];
	for (int y = 0; y < DISP_H; y += 2) {
		for (int x = 0; x < DISP_W; x++) {
#if DEBUG
			// Assuming correct behaviour, the display buffer should always be
			// valid, so this is only enabled when debugging
			int ch_top = (*m->disp)[y][x];
			int ch_bot = (*m->disp)[y + 1][x];
			if (ch_bot < 0 || ch_bot > 3 || ch_top < 0 || ch_top > 3) {
				DEBUG_PRINT("Invalid display buffer values:\t top=%d, bot=%d\n",
				            ch_top, ch_bot);
			}
#endif
			// 'tmp' maps to block characters 'C_BL_<block>'
			int tmp = (*m->disp)[y][x] + 2 * ((*m->disp)[y + 1][x]) + 1;
			setcchar(&row_buf[x], L"\u2580", A_NORMAL, (short)tmp, NULL);
		}
		mvwadd_wchnstr(win, y / 2 + 1, 1, row_buf, DISP_W);
	}
}

// This is really ugly
// Should probably make disasm queue just return
// an array of str pointers in the correct order
// so the weird queue logic is contained there
void draw_side(mach_t *m, WINDOW *win) {
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, "%s", "DEBUG");

	const instr_queue_t *queue = get_instr_queue();
	const int width = INSTR_QUEUE_SIZE / 2;

	for (int i = 0; i < INSTR_QUEUE_SIZE; i++) {
		const char *opc =
		    op_to_str(queue->data[(queue->head + i) % INSTR_QUEUE_SIZE]);
		const uint16_t addr = m->PC - width + 2 * i;

		mvwprintw(win, i + 1, 1, "%d | %s %s", addr, opc,
		          i == width ? "<- PC" : "");
	}
}

void draw_bot(mach_t *m, WINDOW *win) {
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 2, 2, "%s", "Bottom Window");
}