#include "cpu.h"
#include "instructions.h"

#include <stdlib.h>

cpu *newCpu() {
    cpu *c = calloc(1, sizeof(cpu));
    c->running = true;
    return c;
}
void freeCpu(cpu *c) {
    free(c);
}

uint16_t getPC(cpu *c) {
    return c->S[c->SP];
}
void setPC(cpu *c, uint16_t newVal) {
    c->S[c->SP] = newVal & 0x3FFF;
}

uint8_t fetchByte(cpu *c) {
    uint16_t PC = getPC(c);
    uint8_t byte = c->memory[PC];
    setPC(c, (PC + 1) & 0x3FFF);

    return byte;
}

void decodeExecute(cpu *c) {
    uint8_t opcode = fetchByte(c);

    if (((opcode & 0xFE) == 0x00) || (opcode == 0xFF)) {
        HLT(c);
    }
    if ((opcode & 0xC7) == 0x00) {
        reg r = (opcode >> 3) & 0x07; 
        INr(c, r);
    }
}