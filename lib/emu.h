#ifndef R8_EMU_H
#define R8_EMU_H

#include "instr.h"
#include "mach.h"
#include <stdint.h>

uint16_t fetch(mach_t *m, uint16_t address);
instr_t decode(uint16_t ins);
int execute(mach_t *m, uint16_t ins);
int step(mach_t *m);

#endif