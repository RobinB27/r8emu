#include "layout.h"
#include "disp.h"
#include "emu.h"
#include "mach.h"
#include "util.h"
#include <ncurses.h>
#include <unistd.h>

/**
    For every window:
    - Add render method in `disp.c`
    - Add a window here
    - Build the window in `build_layout`
    - Update it in `update_layout`
    - Add cleanup to `destroy_win`
*/
static WINDOW *win_buf = NULL;
static WINDOW *win_rom = NULL;
static WINDOW *win_keypad = NULL;
static WINDOW *win_speed = NULL;
static WINDOW *win_color = NULL;

static const char *title_msg = "R8 Emulator";
static const char *hint_msg =
    "Press 'ESC' to quit, 'p' to pause, 'Arrow Down' to single-step";

/**
    Very hacky. Force ncurses to disable optimizations
    which cause screen tearing: Forces redraws to wait
    until the buffer update is complete.
*/
static void sync_doupdate(void) {
	static const char bsu[] = "\033[?2026h"; // begin synchronized update
	static const char esu[] = "\033[?2026l"; // end synchronized update
	if (write(STDOUT_FILENO, bsu, sizeof bsu - 1) < 0) {
	}
	doupdate();
	if (write(STDOUT_FILENO, esu, sizeof esu - 1) < 0) {
	}
}

/**
    Must pass pointer to pointer so this
    can unassign the original pointer.
*/
static inline void destroy_win(WINDOW **win) {
	if (*win)
		delwin(*win);
	*win = NULL;
}

void destroy_layout(void) {
	destroy_win(&win_buf);
	destroy_win(&win_rom);
	destroy_win(&win_keypad);
	destroy_win(&win_speed);
	destroy_win(&win_color);
}

int build_layout(void) {
	destroy_layout();

	win_buf = newwin(WIN_BUF_H, WIN_BUF_W, WIN_BUF_Y, WIN_BUF_X);
	if (!win_buf)
		return -1;

	if (COLS >= T_MIN_SIDE_WIDTH) {
		win_rom = newwin(WIN_SIDE_HEIGHT,
		                 clampi(COLS - (WIN_BUF_W + 2), WIN_SIDE_MIN_WIDTH,
		                        WIN_SIDE_MAX_WIDTH),
		                 WIN_SIDE_Y, WIN_SIDE_X);
		if (!win_rom)
			return -1;
	}

	if (LINES >= T_MIN_BOT_HEIGHT) {
		win_keypad =
		    newwin(WIN_BOT_HEIGHT, WIN_BOT_WIDTH, WIN_BOT_Y, WIN_BOT_X);
		win_speed =
		    newwin(WIN_SPEED_HEIGHT, WIN_SPEED_WIDTH, WIN_SPEED_Y, WIN_SPEED_X);
		win_color =
		    newwin(WIN_COLOR_HEIGHT, WIN_COLOR_WIDTH, WIN_COLOR_Y, WIN_COLOR_X);
		if (!win_keypad || !win_speed || !win_color)
			return -1;
	}

	return 0;
}

void update_layout(mach_t *m, int mode_emu) {
	frame(title_msg, hint_msg);

	if (LINES >= T_MIN_HEIGHT && COLS >= T_MIN_WIDTH) {
		draw_buf(m, win_buf);
		wnoutrefresh(stdscr);
		wnoutrefresh(win_buf);
	} else {
		mvprintw(LINES / 2 - 1, 1, "Terminal must be at least %dx%d\n",
		         T_MIN_WIDTH, T_MIN_HEIGHT);
		wnoutrefresh(stdscr);
	}

	if (LINES >= T_MIN_BOT_HEIGHT) {
		draw_keypad(m, win_keypad);
		draw_speed(win_speed);
		draw_color(win_color);
		wnoutrefresh(win_keypad);
		wnoutrefresh(win_speed);
		wnoutrefresh(win_color);
	}

	// Return early if emulator is running
	if (mode_emu == MODE_RUNNING) {
		sync_doupdate();
		return;
	}
	// Debug windows
	if (COLS >= T_MIN_SIDE_WIDTH)
		draw_rom(m, win_rom);

	wnoutrefresh(win_rom);
	sync_doupdate();
}