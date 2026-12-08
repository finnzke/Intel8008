#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stdbool.h>

#define MEMORY_SIZE 16384

typedef struct {
    // 8-bit registers
    uint8_t A;
    uint8_t B, C, D, E;
    uint8_t H, L;

    // 8-level, 14-bit push-down address stack
    uint16_t S[8];
    // 3-bit stack pointer
    uint8_t SP;

    // 1-bit flags
    uint8_t CF, PF, ZF, SF;

    // running flag
    bool running;

    // 16KB memory
    uint8_t memory[MEMORY_SIZE];
} cpu;

// initialise and free instance of cpu
cpu *newCpu(void);
void freeCpu(cpu *c);

// set and get current PC value
uint16_t getPC(cpu *c);
void setPC(cpu *c, uint16_t newVal);

// return next byte from memory
uint8_t fetchByte(cpu *c);

// decode and execute an instruction from memory
void fetchDecodeExecute(cpu *c);

// running loop
void run(cpu *c);

#endif