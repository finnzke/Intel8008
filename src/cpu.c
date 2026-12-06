#include "cpu.h"

#include <stdlib.h>

cpu *newCpu() {
    cpu *c = calloc(1, sizeof(cpu));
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