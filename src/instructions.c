#include "instructions.h"
#include "cpu.h"

#include <stdint.h>

uint16_t getHL(cpu *c) {
    return ((c->H & 0x3F) << 8) | c->L;
}

uint8_t readReg(cpu *c, reg r) {
    switch (r) {
        case A: return c->A;
        case B: return c->B;
        case C: return c->C;
        case D: return c->D;
        case E: return c->E;
        case H: return c->H;
        case L: return c->L;
        case M: return c->memory[getHL(c)];
        default: return 0;
    }
}
void writeReg(cpu *c, reg r, uint8_t val) {
    switch (r) {
        case A: c->A = val; break;
        case B: c->B = val; break;
        case C: c->C = val; break;
        case D: c->D = val; break;
        case E: c->E = val; break;
        case H: c->H = val; break;
        case L: c->L = val; break;
        case M: c->memory[getHL(c)] = val; break;
        default: break;
    }
}

uint8_t getParityEven(uint8_t val) {
    uint8_t count = 0;

    for (int i = 0; i < 8; i++) {
        count += (val >> i) & 0x01;
    }

    return (count % 2) == 0;
}

void HLT(cpu *c) {
    c->running = false;
}
void INr(cpu *c, reg r) {
    if (r == A || r == M) return;

    uint8_t newVal = readReg(c, r) + 1;
    writeReg(c, r, newVal);

    c->ZF = (newVal == 0);
    c->SF = (newVal & 0x80) != 0;
    c->PF = getParityEven(newVal);
}
void DCr(cpu *c, reg r) {
    if (r == A || r == M) return;

    uint8_t newVal = readReg(c, r) - 1;
    writeReg(c, r, newVal);

    c->ZF = (newVal == 0);
    c->SF = (newVal & 0x80) != 0;
    c->PF = getParityEven(newVal);
}
void RLC(cpu *c) {
    c->CF = c->A >> 7;
    c->A = (c->A << 1) | c->CF;
}