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

#define WIN_SIDE_HEIGHT (WIN_BUF_H)
#define WIN_SIDE_MIN_WIDTH 12
#define WIN_SIDE_MAX_WIDTH 24
#define WIN_SIDE_X (WIN_BUF_W + 2)
#define WIN_SIDE_Y 2

#define WIN_SIDE_MIN_WIDTH_VX 17
#define WIN_SIDE_MIN_WIDTH_VY 20
#define WIN_SIDE_MIN_WIDTH_IMM 24

#define T_MIN_SIDE_WIDTH (T_MIN_WIDTH + 2 + WIN_SIDE_MIN_WIDTH)

#define WIN_BOT_X 2
#define WIN_BOT_Y (WIN_BUF_H + 2)
#define WIN_BOT_HEIGHT 9
#define WIN_BOT_WIDTH 14

#define T_MIN_BOT_HEIGHT (T_MIN_HEIGHT + 2 + WIN_BUF_H / 2)

#define WIN_SPEED_HEIGHT 4
#define WIN_SPEED_WIDTH 18
#define WIN_SPEED_Y (WIN_BUF_H + 2)
#define WIN_SPEED_X (WIN_BOT_X + WIN_BOT_WIDTH + 2)

#define WIN_COLOR_HEIGHT 4
#define WIN_COLOR_WIDTH 21
#define WIN_COLOR_Y (WIN_BUF_H + 2)
#define WIN_COLOR_X (WIN_BOT_X + WIN_BOT_WIDTH + 2 + WIN_SPEED_WIDTH)

void destroy_layout(void);
int build_layout(void);
void update_layout(mach_t *m, int emu_mode);

#endif