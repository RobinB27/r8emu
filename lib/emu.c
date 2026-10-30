#include "debug.h"
#include "emu.h"
#include "instr.h"
#include "mach.h"
#include <stdint.h>

static inline uint16_t reverse(uint16_t word) {
	uint16_t acc = 0;
	for (unsigned i = 0; i < 16; i++) {
		acc = (uint16_t)((acc << 1) | (word & 1u));
		word >>= 1;
	}
	return acc;
}

inline uint16_t fetch(mach *m) {
	return (uint16_t)(*m->mem)[m->PC] | ((uint16_t)(*m->mem)[m->PC + 1] << 8);
}

instr_t decode(uint16_t ins) {
	switch ((ins & M_OPC) >> 12) {
	case 0x0u:
		if ((ins & 0x0fffu) == 0x0E0u)
			return I_00E0;
		else if ((ins & 0x0fffu) == 0x0EEu)
			return I_00EE;
		else
			return I_0NNN;
	case 0x1u:
		return I_1NNN;
	case 0x2u:
		return I_2NNN;
	case 0x3u:
		return I_3XNN;
	case 0x4u:
		return I_4XNN;
	case 0x5u:
		if ((ins & 0x000fu) == 0x0u)
			return I_5XY0;
		else
			return I_INVL;
	case 0x6u:
		return I_6XNN;
	case 0x7u:
		return I_7XNN;
	case 0x8u:
		if ((ins & 0x000fu) > 0x7u && (ins & 0x000fu) != 0xEu)
			return I_INVL;
		else if ((ins & 0x000fu) == 0xEu)
			return I_8XYE;
		else
			return I_8XY0 + (instr_t)((ins & 0x000fu));
	case 0x9u:
		if ((ins & 0x000fu) == 0)
			return I_9XY0;
		else
			return I_INVL;
	case 0xAu:
		return I_ANNN;
	case 0xBu:
		return I_BNNN;
	case 0xCu:
		return I_CXNN;
	case 0xDu:
		return I_DXYN;
	case 0xEu:
		if ((ins & 0x00ffu) == 0xA1u)
			return I_EXA1;
		else if ((ins & 0x00ffu) == 0x9Eu)
			return I_EX9E;
		else
			return I_INVL;
	case 0xFu:
		switch ((ins & 0x00f0u) >> 4) {
		case 0x0u:
			if ((ins & 0x000fu) == 0x7u)
				return I_FX07;
			else if ((ins & 0x000fu) == 0xAu)
				return I_FX0A;
			else
				return I_INVL;
		case 0x1u:
			if ((ins & 0x000fu) == 0x5u)
				return I_FX15;
			else if ((ins & 0x000fu) == 0x8u)
				return I_FX18;
			else if ((ins & 0x000fu) == 0xEu)
				return I_FX1E;
			else
				return I_INVL;
		case 0x2u:
			if ((ins & 0x000fu) == 0x9u)
				return I_FX29;
			else
				return I_INVL;
		case 0x3u:
			if ((ins & 0x000fu) == 0x3u)
				return I_FX33;
			else
				return I_INVL;
		case 0x5u:
			if ((ins & 0x000fu) == 0x5u)
				return I_FX55;
			else
				return I_INVL;
		case 0x6u:
			if ((ins & 0x000fu) == 0x5u)
				return I_FX65;
			else
				return I_INVL;
		default:
			return I_INVL;
		}
	default:
		return I_INVL;
	}
}

int execute(mach *m, uint16_t ins) {
	instr_t op = decode(ins);

	if (op == I_INVL) {
		DEBUG_PRINT("Received invalid instruction %s\n", op_to_str(op));
		return -1;
	}
    DEBUG_PRINT("%s\n", op_to_str(op));

	switch (op) {
        DEBUG_PRINT("Execution not implemented.\n");
        return -1;
		break;
	}

	return 0;
}

int step(mach *m) { return execute(m, fetch(m)); }