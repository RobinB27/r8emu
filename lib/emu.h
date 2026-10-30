#ifndef R8_EMU_H
#define R8_EMU_H

#include "instr.h"
#include "mach.h"
#include <stdint.h>

uint16_t fetch(mach *m);
instr_t decode(uint16_t ins);
int execute(mach *m, uint16_t ins);
int step(mach *m);

#endif