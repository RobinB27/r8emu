#include "instr.h"
#include "debug.h"
#include <stddef.h>

static const char *op_table[I_CNT] = {
    "0NNN", "00E0", "00EE", "1NNN", "2NNN", "3XNN", "4XNN", "5XY0", "6XNN",
    "7XNN", "8XY0", "8XY1", "8XY2", "8XY3", "8XY4", "8XY5", "8XY6", "8XY7",
    "8XYE", "9XY0", "ANNN", "BNNN", "CXNN", "DXYN", "EX9E", "EXA1", "FX07",
    "FX0A", "FX15", "FX18", "FX1E", "FX29", "FX33", "FX55", "FX65", "INVL"};

const char* op_to_str(instr_t op) {
    if (op >= I_CNT) {
        DEBUG_PRINT("Received invalid opcode value: %u\n", op);
        return NULL;
    } else
        return op_table[op];
}