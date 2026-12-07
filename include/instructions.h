#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include "cpu.h"

#include <stdint.h>

typedef enum {
    A = 0,
    B = 1,
    C = 2,
    D = 3,
    E = 4,
    H = 5,
    L = 6,
    M = 7
} reg;

uint8_t readReg(cpu *c, reg r);
void writeReg(cpu *c, reg r, uint8_t val);

void HLT(cpu *c);
void INr(cpu *c, reg r);

#endif