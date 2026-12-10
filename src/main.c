#include "cpu.h"

#include <stdio.h>

int main() {
    cpu *c = newCpu();
    if (c == NULL) {return 1;}

    c->memory[0] = 0x02;
    c->memory[1] = 0x00;

    c->A = 0x25;

    printf("A: %d\n", c->A);
    run(c);
    printf("A: %d\n", c->A);
    printf("CF: %d\n", c->CF);

    freeCpu(c);

    return 0;
}