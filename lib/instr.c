#include "instr.h"
#include "debug.h"
#include <stdbool.h>
#include <stddef.h>

static const char *op_table[I_CNT] = {
    "0NNN", "00E0", "00EE", "1NNN", "2NNN", "3XNN", "4XNN", "5XY0",
    "6XNN", "7XNN", "8XY0", "8XY1", "8XY2", "8XY3", "8XY4", "8XY5",
    "8XY6", "8XY7", "8XYE", "9XY0", "ANNN", "BNNN", "CXNN", "DXYN",
    "EX9E", "EXA1", "FX07", "FX0A", "FX15", "FX18", "FX1E", "FX29",
    "FX33", "FX55", "FX65", "INVL", "NONE"};

const instr_fields_t instr_fields[I_CNT] = {
    [I_0NNN] = {false, false, 3}, [I_00E0] = {false, false, 0},
    [I_00EE] = {false, false, 0}, [I_1NNN] = {false, false, 3},
    [I_2NNN] = {false, false, 3}, [I_3XNN] = {true, false, 2},
    [I_4XNN] = {true, false, 2},  [I_5XY0] = {true, true, 0},
    [I_6XNN] = {true, false, 2},  [I_7XNN] = {true, false, 2},
    [I_8XY0] = {true, true, 0},   [I_8XY1] = {true, true, 0},
    [I_8XY2] = {true, true, 0},   [I_8XY3] = {true, true, 0},
    [I_8XY4] = {true, true, 0},   [I_8XY5] = {true, true, 0},
    [I_8XY6] = {true, true, 0},   [I_8XY7] = {true, true, 0},
    [I_8XYE] = {true, true, 0},   [I_9XY0] = {true, true, 0},
    [I_ANNN] = {false, false, 3}, [I_BNNN] = {false, false, 3},
    [I_CXNN] = {true, false, 2},  [I_DXYN] = {true, true, 1},
    [I_EX9E] = {true, false, 0},  [I_EXA1] = {true, false, 0},
    [I_FX07] = {true, false, 0},  [I_FX0A] = {true, false, 0},
    [I_FX15] = {true, false, 0},  [I_FX18] = {true, false, 0},
    [I_FX1E] = {true, false, 0},  [I_FX29] = {true, false, 0},
    [I_FX33] = {true, false, 0},  [I_FX55] = {true, false, 0},
    [I_FX65] = {true, false, 0},
};

const char *op_to_str(instr_t op) {
	if (op >= I_CNT) {
		DEBUG_PRINT("Received invalid opcode value: %u\n", op);
		return NULL;
	} else
		return op_table[op];
}