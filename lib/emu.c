#include "emu.h"
#include "debug.h"
#include "font.h"
#include "input.h"
#include "instr.h"
#include "mach.h"
#include "u8_rand.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int emu_blocked = 0;
int loop_mode = MODE_RUNNING;
int emu_mode = MODE_RUNNING;
int64_t instr_per_frame = 40;

static inline bool bhas_carry(uint8_t x, uint8_t y) {
	return (x > UINT8_MAX - y);
}

static inline bool bhas_borrow(uint8_t x, uint8_t y) { return (x < y); }

static inline int set_pc(mach_t *m, uint16_t pc) {
	if (pc >= MEM_SIZE) {
		DEBUG_PRINT("Program counter reached memory bounds\n");
		return EXIT_FAILURE;
	}
	m->PC = pc;
	return EXIT_SUCCESS;
}

static inline int inc_pc(mach_t *m) { return set_pc(m, m->PC + 2); }

static inline int wpush_stk(mach_t *m, uint16_t val) {
	if (m->SP + 2 >= STACK_SIZE) {
		DEBUG_PRINT("Stack overflow\n");
		return EXIT_FAILURE;
	}
	m->SP += 2;
	memcpy(&((*m->stack)[m->SP]), &val, sizeof(uint16_t));
	return EXIT_SUCCESS;
}

static inline int wpop_stk(mach_t *m, uint16_t *dest) {
	if (m->SP <= 1) {
#if DEBUG
		if (m->SP == 1)
			DEBUG_PRINT("Popped from misaligned stack\n");
		else
			DEBUG_PRINT("Popped from empty stack\n");
#endif
		return EXIT_FAILURE;
	}
	memcpy(dest, &((*m->stack)[m->SP]), sizeof(uint16_t));
	m->SP -= 2;
	return EXIT_SUCCESS;
}

/**
    Updates the CHIP-8 ISA timers.
    This happens 60 times per second,
    independent from instruction execution speed.
*/
void tick_timers(mach_t *m) {
	m->sound = m->sound > 0 ? m->sound - 1 : m->sound;
	m->delay = m->delay > 0 ? m->delay - 1 : m->delay;
}

/**
    Fetch the instruction at the given address on this
    machine state. Reads in big-endian byte order.
*/
uint16_t fetch(mach_t *m, uint16_t address) {
	return (uint16_t)(*m->mem)[address + 1] |
	       ((uint16_t)(*m->mem)[address] << 8);
}

/**
    Decodes the given instruction into
    a symbolic constant representing the
    corresponding opcode.
*/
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

/**
    Executes the instruction provided as
    an argument on the current machine state.
*/
int execute(mach_t *m, uint16_t ins) {
	instr_t op = decode(ins);

	if (op == I_INVL) {
		DEBUG_PRINT("Received invalid instruction %s\n", op_to_str(op));
		return EXIT_FAILURE;
	}
	DEBUG_PRINT("%s\n", op_to_str(op));

	switch (op) {
	case I_0NNN:
		DEBUG_PRINT(
		    "Machine subroutine not supported (0NNN). Skipping instruction.\n");
		inc_pc(m);
		break;
	case I_00E0:
		memset(m->disp, 0u, DISP_H * DISP_W);
		inc_pc(m);
		break;
	case I_00EE:
		// Return to caller, then increment (so call doesn't loop)
		wpop_stk(m, &(m->PC));
		inc_pc(m);
		break;
	case I_1NNN:
		set_pc(m, I_NNN(ins));
		break;
	case I_2NNN:
		wpush_stk(m, m->PC);
		set_pc(m, I_NNN(ins));
		break;
	case I_3XNN:
		if (VX(m, ins) == I_NN(ins))
			set_pc(m, m->PC + 4u);
		else
			inc_pc(m);
		break;
	case I_4XNN:
		if (VX(m, ins) != I_NN(ins))
			set_pc(m, m->PC + 4u);
		else
			inc_pc(m);
		break;
	case I_5XY0:
		if (VX(m, ins) == VY(m, ins))
			set_pc(m, m->PC + 4u);
		else
			inc_pc(m);
		break;
	case I_6XNN:
		VX(m, ins) = I_NN(ins);
		inc_pc(m);
		break;
	case I_7XNN:
		VX(m, ins) += I_NN(ins);
		inc_pc(m);
		break;
	case I_8XY0:
		VX(m, ins) = VY(m, ins);
		inc_pc(m);
		break;
	case I_8XY1:
		VX(m, ins) = VX(m, ins) | VY(m, ins);
		m->V[0xFu] = 0x0u;
		inc_pc(m);
		break;
	case I_8XY2:
		VX(m, ins) = VX(m, ins) & VY(m, ins);
		m->V[0xFu] = 0x0u;
		inc_pc(m);
		break;
	case I_8XY3:
		VX(m, ins) = VX(m, ins) ^ VY(m, ins);
		m->V[0xFu] = 0x0u;
		inc_pc(m);
		break;
	case I_8XY4: {
		uint8_t x = VX(m, ins), y = VY(m, ins);
		VX(m, ins) = VX(m, ins) + VY(m, ins);
		m->V[0xFu] = bhas_carry(x, y);
		inc_pc(m);
		break;
	}
	case I_8XY5: {
		uint8_t x = VX(m, ins), y = VY(m, ins);
		VX(m, ins) = VX(m, ins) - VY(m, ins);
		m->V[0xFu] = !bhas_borrow(x, y);
		inc_pc(m);
		break;
	}
	case I_8XY6: {
#if COMPAT
		VX(m, ins) = VY(m, ins);
#endif
		uint8_t x = VX(m, ins);
		VX(m, ins) >>= 1u;
		m->V[0xFu] = x & 0x1u;
		inc_pc(m);
		break;
	}
	case I_8XY7: {
		uint8_t x = VX(m, ins), y = VY(m, ins);
		VX(m, ins) = VY(m, ins) - VX(m, ins);
		m->V[0xFu] = !bhas_borrow(y, x);
		inc_pc(m);
		break;
	}
	case I_8XYE: {
#if COMPAT
		VX(m, ins) = VY(m, ins);
#endif
		uint8_t x = VX(m, ins);
		VX(m, ins) <<= 1u;
		m->V[0xFu] = (x & 0x80u) >> 7u;
		inc_pc(m);
		break;
	}
	case I_9XY0:
		if (VX(m, ins) != VY(m, ins))
			set_pc(m, m->PC + 4u);
		else
			inc_pc(m);
		break;
	case I_ANNN:
		m->I = I_NNN(ins);
		inc_pc(m);
		break;
	case I_BNNN:
#if COMPAT
		set_pc(m, (uint16_t)m->V[0x0u] + (uint16_t)I_NNN(ins));
#else
		set_pc(m, (uint16_t)VX(m, ins) + (uint16_t)I_NNN(ins));
#endif
		break;
	case I_CXNN:
		VX(m, ins) = I_NN(ins) & rand_u8();
		inc_pc(m);
		break;
	case I_DXYN: {
		// wrap initial coords, don't wrap drawing
		uint8_t x = VX(m, ins) % DISP_W;
		uint8_t y = VY(m, ins) % DISP_H;
		m->V[0xFu] = 0x0u;
		if (m->I + I_N(ins) >= MEM_SIZE) {
			fprintf(stderr, "DXYN: Segmentation fault\n");
			exit(EXIT_FAILURE);
		}
		for (unsigned i = 0u; i < I_N(ins); i++) {
			if (y + i >= DISP_H)
				break;
			for (unsigned j = 0u; j < 8u; j++) {
				if (x + j >= DISP_W)
					break;
				if ((((*m->mem)[m->I + i] >> (7 - j)) & 0x1u) == 0x1u) {
					m->V[0xFu] |= (*m->disp)[y + i][x + j];
					(*m->disp)[y + i][x + j] = 1u - (*m->disp)[y + i][x + j];
				}
			}
		}
		inc_pc(m);
#if COMPAT
		// Cosmac VIP only allows 1 render per frame (60Hz)
		emu_blocked = 1;
#endif
		break;
	}
	case I_EX9E:
		if (VX(m, ins) >= 16u) {
			DEBUG_PRINT("EX9E received value VX >= 16. Skipping instruction.");
			inc_pc(m);
		} else if (m->input[VX(m, ins)] > 0)
			set_pc(m, m->PC + 4);
		else
			inc_pc(m);
		break;
	case I_EXA1:
		if (VX(m, ins) >= 16u) {
			DEBUG_PRINT("EX9E received value VX >= 16. Skipping instruction.");
			inc_pc(m);
		} else if (m->input[VX(m, ins)] == 0)
			set_pc(m, m->PC + 4);
		else
			inc_pc(m);
		break;
	case I_FX07:
		VX(m, ins) = m->delay;
		inc_pc(m);
		break;
	case I_FX0A:
		// COSMAC: only unblocks on key release

		// Block until input, timers keep going
		if (input_none_pressed(m->input)) {
			// Ambiguous ins: lowest hex-code input is saved
			VX(m, ins) = input_lowest_pressed(m->input);
			inc_pc(m);
		}
		break;
	case I_FX15:
		m->delay = VX(m, ins);
		inc_pc(m);
		break;
	case I_FX18:
		m->sound = VX(m, ins);
		inc_pc(m);
		break;
	case I_FX1E:
		m->I += VX(m, ins);
		inc_pc(m);
		break;
	case I_FX29:
		m->I = FONT_START + 5u * (VX(m, ins) & 0xFu);
#if DEBUG
		if (VX(m, ins) > 0xFu)
			DEBUG_PRINT("FX29 received value above 0xF: %u\n", VX(m, ins));
#endif
		inc_pc(m);
		break;
	case I_FX33:
		m->SC = VX(m, ins);
		for (int i = 2; i >= 0; i--) {
			// Bitmask prevents overflow
			(*m->mem)[(m->I + i) & 0x0FFFu] = VX(m, ins) % 10;
			VX(m, ins) /= 10;
		}
		inc_pc(m);
		break;
	case I_FX55:
#if COMPAT
		for (unsigned i = 0; i <= ((ins & M_X) >> 8); i++) {
			(*m->mem)[m->I] = m->V[i];
			m->I++;
		}
#else
		for (unsigned i = 0; i <= ((ins & M_X) >> 8); i++) {
			(*m->mem)[m->I + i] = m->V[i];
		}
#endif
		inc_pc(m);
		break;
	case I_FX65:
#if COMPAT
		for (unsigned i = 0; i <= ((ins & M_X) >> 8); i++) {
			m->V[i] = (*m->mem)[m->I++];
		}
#else
		for (unsigned i = 0; i <= ((ins & M_X) >> 8); i++)
			m->V[i] = (*m->mem)[m->I + i];
#endif
		inc_pc(m);
		break;
	default:
		DEBUG_PRINT("Execution not implemented for operation: %s\n",
		            op_to_str(op));
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

/**
    For the given machine state: fetches the
    instruction at current PC & executes it
*/
int step(mach_t *m) {
	return execute(m, fetch(m, m->PC));
}