#include "instructions.h"
#include "cpu.h"

#include <stdint.h>

uint8_t readReg(cpu *c, reg r) {
    switch (r) {
        case A: return c->A;
        case B: return c->B;
        case C: return c->C;
        case D: return c->D;
        case E: return c->E;
        case H: return c->H;
        case L: return c->L;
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
    }
}

void HLT(cpu *c) {
    c->running = false;
}
void INr(cpu *c, reg r) {
    uint8_t newVal = readReg(c, r) + 1;
    writeReg(c, r, newVal);
}