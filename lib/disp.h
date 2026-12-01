#ifndef R8_DISP
#define R8_DISP

#include "mach.h"
#include "ncurses.h"

typedef struct {
	short bg, fg;
} theme_t;

#define THEME_COUNT 8

// Number of instructions shown in the ROM view
#define DISASM_ROWS 15

#define INSTR_NONE 0xFFFFu

extern int theme_id;
extern const theme_t themes_8[THEME_COUNT];
extern const theme_t themes_256[THEME_COUNT];

static inline const theme_t *get_theme(void) {
	return (COLORS >= 256 ? themes_256 : themes_8) + theme_id;
}

uint16_t disasm_view_start(uint16_t pc);
int init_curses(void);
void swap_theme(void);
void frame(const char *title, const char *hint);
void draw_buf(mach_t *m, WINDOW *win);
void draw_rom(mach_t *m, WINDOW *win);
void draw_keypad(mach_t *m, WINDOW *win);
void draw_speed(WINDOW *win);
void draw_color(WINDOW *win);
#endif