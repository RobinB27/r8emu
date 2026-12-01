#ifndef R8_EMU_H
#define R8_EMU_H

#include "instr.h"
#include "mach.h"
#include <stdint.h>

#define MODE_RUNNING 0
#define MODE_STOPPED 1
#define change_mode(mode) ((mode) = 1 - (mode))
#define quit_loop() (loop_mode = MODE_STOPPED)

extern int emu_blocked;
extern int loop_mode;
extern int emu_mode;
extern int64_t instr_per_frame;

uint16_t fetch(mach_t *m, uint16_t address);
instr_t decode(uint16_t ins);
int execute(mach_t *m, uint16_t ins);
int step(mach_t *m);
void tick_timers(mach_t *m);

#endif