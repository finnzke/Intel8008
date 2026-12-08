#include "cpu.h"

#include <stdio.h>

int main() {
    cpu *c = newCpu();
    if (c == NULL) {return 1;}

    c->memory[0] = 0x08;
    c->memory[1] = 0x08;
    c->memory[2] = 0x09;
    c->memory[3] = 0x00;

    printf("B: %d\n", c->B);
    run(c);
    printf("B: %d\n", c->B);

    freeCpu(c);

    return 0;
}