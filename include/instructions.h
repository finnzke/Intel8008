#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include "cpu.h"

#include <stdint.h>

// match registers to corresponding numbers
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

// return the combined 14-bit value HL
uint16_t getHL(cpu *c);

// read and write the values stored in registers
uint8_t readReg(cpu *c, reg r);
void writeReg(cpu *c, reg r, uint8_t val);

// return the parity of an 8-bit value
uint8_t getParityEven(uint8_t val);

// halt cpu
void HLT(cpu *c);
// increment register by 1
void INr(cpu *c, reg r);
// decrement register by 1
void DCr(cpu *c, reg r);
// left rotate A bits by 1
void RLC(cpu *c);

#endif