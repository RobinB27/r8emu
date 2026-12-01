#include "emu.h"
#include "input.h"
#include "instr.h"
#include "layout.h"
#include <stdint.h>
#include <stdio.h>
#if DEBUG
#include "debug.h"
#include <stdlib.h>
#endif

#include "disp.h"
#include "mach.h"
#include "ncurses.h"
#include <locale.h>

// For TUI with color support
const theme_t themes_256[] = {
    {16, 231}, {16, 214}, {16, 46}, {106, 22},
    {231, 16}, {18, 231}, {17, 51}, {235, 250},
};

// No color support fallback
const theme_t themes_8[] = {
    {COLOR_BLACK, COLOR_WHITE}, {COLOR_BLACK, COLOR_YELLOW},
    {COLOR_BLACK, COLOR_GREEN}, {COLOR_GREEN, COLOR_BLACK},
    {COLOR_WHITE, COLOR_BLACK}, {COLOR_BLUE, COLOR_WHITE},
    {COLOR_BLUE, COLOR_CYAN},   {COLOR_BLACK, COLOR_WHITE},
};

// 0 is reserved
enum { C_BL_EMPTY = 1, C_BL_TOP, C_BL_BOT, C_BL_FULL };

int theme_id = 0;
int COL_BG = COLOR_BLACK;
int COL_FG = COLOR_WHITE;

void draw_box(WINDOW *win, int x, int y, int h, int w) {
	mvwhline(win, y, x + 1, ACS_HLINE, w - 2);
	mvwhline(win, y + h - 1, x + 1, ACS_HLINE, w - 2);
	mvwvline(win, y + 1, x, ACS_VLINE, h - 2);
	mvwvline(win, y + 1, x + w - 1, ACS_VLINE, h - 2);

	mvwaddch(win, y, x, ACS_ULCORNER);
	mvwaddch(win, y, x + w - 1, ACS_URCORNER);
	mvwaddch(win, y + h - 1, x, ACS_LLCORNER);
	mvwaddch(win, y + h - 1, x + w - 1, ACS_LRCORNER);
}

void set_colors(void) {
	init_pair(C_BL_EMPTY, COL_BG, COL_BG);
	init_pair(C_BL_BOT, COL_BG, COL_FG);
	init_pair(C_BL_TOP, COL_FG, COL_BG);
	init_pair(C_BL_FULL, COL_FG, COL_FG);
}

void swap_theme(void) {
	theme_id = (theme_id + 1) % THEME_COUNT;
	const theme_t *t = (COLORS >= 256 ? themes_256 : themes_8) + theme_id;
	COL_BG = t->bg;
	COL_FG = t->fg;
	set_colors();
}

int init_curses(void) {
	// Change locale to system locale (likely UTF-8)
	setlocale(LC_ALL, "");
	initscr();
	set_escdelay(25); // Normally waits longer for combos: not needed
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);

	if (!has_colors()) {
		endwin();
		fprintf(stderr, "r8emu requires terminal with color support\n");
		return -1;
	}

	start_color();
	use_default_colors();
	set_colors();

	return 0;
}

/**
    Add a message `title` to the top of the frame
    and a `hint` at the bottom.
*/
void frame(const char *title, const char *hint) {
	erase();

	attron(A_BOLD);
	mvprintw(0, 2, "%s", title);
	attroff(A_BOLD);

	if (emu_mode == MODE_STOPPED) {
		attron(A_DIM);
		printw(" (paused)");
		attroff(A_DIM);
	}

	attron(A_DIM);
	mvprintw(LINES - 2, 2, "%s", hint);
	attroff(A_DIM);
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

/**
    Returns the first address of the ROM view for the given `pc`.

    Addresses are paged in, so the PC only rarely points at the same
    location twice. This makes it easier on the eyes, and critically
    also fixes a tearing bug: Ncurses otherwise sees this as scrolling
    and attempts to make optimizations which distort the display.
*/
uint16_t disasm_view_start(uint16_t pc) {
	const uint16_t span = 2u * DISASM_ROWS;
	return (uint16_t)(pc - pc % span);
}

void draw_rom(mach_t *m, WINDOW *win) {
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, "%s", "ROM");

	int w_height, w_width;
	getmaxyx(win, w_height, w_width);
	const int offset = 2;

	wattron(win, A_DIM);
	mvwprintw(win, 1, 1, "ADDR");
	wattroff(win, A_DIM);
	mvwprintw(win, 1, 7, "Opcode");

	if (w_width >= WIN_SIDE_MIN_WIDTH_VX)
		mvwprintw(win, 1, 14, "VX");
	if (w_width >= WIN_SIDE_MIN_WIDTH_VY)
		mvwprintw(win, 1, 17, "VY");
	if (w_width >= WIN_SIDE_MIN_WIDTH_IMM)
		mvwprintw(win, 1, 20, "IMM");

	const uint16_t base = disasm_view_start(m->PC);

	(void)w_height;

	for (int i = 0; i < DISASM_ROWS; i++) {
		uint16_t addr = base + 2u * i;
		uint16_t ins = (addr + 1u < MEM_SIZE) ? fetch(m, addr) : INSTR_NONE;

		instr_t opc = ins == INSTR_NONE ? I_NONE : decode(ins);
		int imm = instr_imm(opc);

		const char *opc_str = op_to_str(opc);
		char VX[16], VY[16], IMM[16];

		snprintf(VX, sizeof(VX), "%d", VX(m, ins));
		snprintf(VY, sizeof(VY), "%d", VY(m, ins));
		snprintf(IMM, sizeof(IMM), "%d", imm);

		if (addr == m->PC) {
			wattron(win, A_BOLD);
			mvwprintw(win, i + offset, 1, "%d    %s", addr, opc_str);
			wattroff(win, A_BOLD);
		} else {
			wattron(win, A_DIM);
			mvwprintw(win, i + offset, 1, "%d", addr);
			wattroff(win, A_DIM);
			wprintw(win, "    ");
			wprintw(win, "%s", opc_str);
		}

		if (instr_uses_vx(opc) && w_width >= WIN_SIDE_MIN_WIDTH_VX)
			mvwprintw(win, i + offset, 14, "%s", VX);
		if (instr_uses_vy(opc) && w_width >= WIN_SIDE_MIN_WIDTH_VY)
			mvwprintw(win, i + offset, 17, "%s", VY);
		if (imm != -1 && w_width >= WIN_SIDE_MIN_WIDTH_IMM)
			mvwprintw(win, i + offset, 20, "%s", IMM);

		mvwvline(win, 1, 6, ACS_VLINE, DISASM_ROWS + 1);
	}
}

void draw_keypad(mach_t *m, WINDOW *win) {
	werase(win);
	box(win, 0, 0);
	mvwprintw(win, 0, 2, "%s", "KEYS");

	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			int key = keypad_layout[4 * i + j];
			int c = index_to_qwerty(key);

			int attr = m->input[key] > 0 ? A_BOLD : A_DIM;
			wattron(win, attr);
			mvwprintw(win, 1 + 2 * i, 2 + 3 * j, "%c", c);
			wattroff(win, attr);
		}
	}
}

void draw_speed(WINDOW *win) {
	werase(win);
	draw_box(win, 0, 0, WIN_SPEED_HEIGHT - 1, WIN_SPEED_WIDTH);
	mvwprintw(win, 0, 2, "%s", "SPEED");
	mvwprintw(win, 1, 1, "%ld Instr/Frame", instr_per_frame);
	wattron(win, A_DIM);
	mvwprintw(win, WIN_SPEED_HEIGHT - 1, 1, "%s", "+/- to change");
	wattroff(win, A_DIM);
}

void draw_color(WINDOW *win) {
	werase(win);
	draw_box(win, 0, 0, WIN_COLOR_HEIGHT - 1, WIN_COLOR_WIDTH);
	mvwprintw(win, 0, 2, "%s", "COLOR");

	wmove(win, 1, 2);

	wattrset(win, COLOR_PAIR(C_BL_EMPTY));
	waddstr(win, "█");
	wattrset(win, COLOR_PAIR(C_BL_FULL));
	waddstr(win, "█");

	wattrset(win, A_NORMAL);
	mvwprintw(win, 1, 5, "Display Color");

	wattron(win, A_DIM);
	mvwprintw(win, WIN_COLOR_HEIGHT - 1, 1, "%s", "'Tab' to switch");
	wattroff(win, A_DIM);
}