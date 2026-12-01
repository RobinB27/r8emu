#ifndef R8_INSTR_H
#define R8_INSTR_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
	bool vx;
	bool vy;
	uint8_t imm;
} instr_fields_t;

typedef uint8_t instr_t;

#define I_CNT 37

#define I_0NNN 0  // Execute assembly subroutine at NNN
#define I_00E0 1  // Clear Screen
#define I_00EE 2  // Return from subroutine
#define I_1NNN 3  // Jump to NNN
#define I_2NNN 4  // Execute ch8 subroutine at NNN
#define I_3XNN 5  // Skip next ins if VX===NN
#define I_4XNN 6  // Skip next ins if VX=/=NN
#define I_5XY0 7  // Skip next ins if VX===VY
#define I_6XNN 8  // Store number NN to VX
#define I_7XNN 9  // Add number NN to VX
#define I_8XY0 10 // Store VY to VX
#define I_8XY1 11 // Set VX to VX OR VY
#define I_8XY2 12 // Set VX to VX AND VY
#define I_8XY3 13 // Set VX to VX XOR VY
#define I_8XY4 14 // Add VY to VX. Set VF to 1 on carry, else 0
#define I_8XY5 15 // Sub VY from VX. Set VF to 1 on borrow, else 0
#define I_8XY6                                                                 \
	16 // Store VY shifted right by 1 into VX. Set VF to lsb before shift.
#define I_8XY7 17 // Set VX to VY - VX. Set VF to 1 on borrow, else 0
#define I_8XYE                                                                 \
	18 // Store VY shifted left by 1 into VX. Set VF to msb before shift
#define I_9XY0 19 // Skip next ins if VX=/=VY
#define I_ANNN 20 // Store address NNN into I
#define I_BNNN 21 // Jump to NNN+V0
#define I_CXNN 22 // Set VX to random with mask NN
#define I_DXYN                                                                 \
	23 // Draw Sprite at VX,VY with N bytes of sprite data at I. Set VF to 1 if
	   // unset pixels are set, else 0
#define I_EX9E 24 // Skip next ins if key of HEX in VX is pressed
#define I_EXA1 25 // Skip next ins if key of HEX in VX is not pressed
#define I_FX07 26 // Store delay timer in VX
#define I_FX0A 27 // Wait for keypress, store key pressed to VX
#define I_FX15 28 // Set delay timer to VX
#define I_FX18 29 // Set sound timer to VX
#define I_FX1E 30 // Add VX to I
#define I_FX29 31 // Set I to addr. of sprite of hex digit in VX
#define I_FX33 32 // Store bin.-coded decimal of value of VX at I,I+1,I+2
#define I_FX55 33 // Store V0 to VX (inclusive) in mem at I. Set I to I+X+1
#define I_FX65 34 // Fill V0 to VX with mem at I. Set I to I+X+1
#define I_INVL 35 // Error value
#define I_NONE 36 // No memory, used by the disassembler

#define M_OPC 0xf000u
#define M_X 0x0f00u
#define M_Y 0x00f0u
#define M_N 0x000fu
#define M_NN 0x00ffu
#define M_NNN 0x0fffu

#define I_VX(ins) ((ins) & M_X)
#define I_VY(ins) ((ins) & M_Y)
#define I_NNN(ins) ((ins) & M_NNN)
#define I_NN(ins) ((ins) & M_NN)
#define I_N(ins) ((ins) & M_N)

extern const instr_fields_t instr_fields[I_CNT];

const char *op_to_str(instr_t op);

static inline int instr_uses_vx(instr_t op) {
	return op < I_CNT && instr_fields[op].vx;
}
static inline int instr_uses_vy(instr_t op) {
	return op < I_CNT && instr_fields[op].vy;
}
static inline int instr_imm_len(instr_t op) {
	return op < I_CNT ? instr_fields[op].imm : 0;
}

static inline int instr_imm(instr_t ins) {
	switch (instr_imm_len(ins)) {
	case 1:
		return I_N(ins);
	case 2:
		return I_NN(ins);
	case 3:
		return I_NNN(ins);
	}
	return -1;
}

#endif