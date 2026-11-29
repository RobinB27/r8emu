#ifndef R8_DISP
#define R8_DISP

#include "mach.h"
#include "ncurses.h"

int init_curses(void);
void frame(const char *title, const char *hint);
void draw_buf(mach_t *m, WINDOW *win);
void draw_side(mach_t *m, WINDOW *win);
void draw_bot(mach_t *m, WINDOW *win);

#endif