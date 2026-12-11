#include "cpu.h"
#include "instructions.h"

#include <stdlib.h>

cpu *newCpu() {
    cpu *c = calloc(1, sizeof(cpu));

    if (c == NULL) {return NULL;}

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
    // mask to 14-bits because 8008 PC is 14-bit
    c->S[c->SP] = newVal & 0x3FFF;
}

uint8_t fetchByte(cpu *c) {
    uint16_t pc = getPC(c);
    uint8_t byte = c->memory[pc];
    // make the PC wrap around using 14-bit mask
    setPC(c, (pc + 1) & 0x3FFF);

    return byte;
}

void fetchDecodeExecute(cpu *c) {
    uint8_t opcode = fetchByte(c);
    
    if (((opcode & 0xFE) == 0x00) || (opcode == 0xFF)) {
        HLT(c);
        return;
    }
    if ((opcode & 0xC7) == 0x00) {
        reg r = (opcode >> 3) & 0x07;
        if (r != A && r != M) {
            INr(c, r);
        }
        return;
    }
    if ((opcode & 0xC7) == 0x01) {
        reg r = (opcode >> 3) & 0x07;
        if (r != A && r != M) {
            DCr(c, r);
        }
        return;
    }
    if (opcode == 0x02) {
        RLC(c);
        return;
    }
}

void run(cpu *c) {
    while (c->running) {
        fetchDecodeExecute(c);
    }
}