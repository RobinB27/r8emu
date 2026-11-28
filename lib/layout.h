#ifndef R8_LAYOUT
#define R8_LAYOUT

#include "mach.h"
#include <ncurses.h>

#define T_MIN_WIDTH (DISP_W + 4)
#define T_MIN_HEIGHT (DISP_H / 2 + 6)

#define WIN_BUF_X 2
#define WIN_BUF_Y 2
#define WIN_BUF_W (DISP_W + 2)
#define WIN_BUF_H (DISP_H / 2 + 2)

#define WIN_SIDE_MIN_WIDTH 10

#define T_MIN_SIDE_WIDTH (T_MIN_WIDTH + 2 + WIN_SIDE_MIN_WIDTH)

#define WIN_SIDE_X (WIN_BUF_W + 2)
#define WIN_SIDE_Y 2

void destroy_layout(void);
int build_layout(void);
void update_layout(mach_t *m);

#endif