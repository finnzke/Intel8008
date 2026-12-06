#include "cpu.h"

#include <stdio.h>

int main() {
    cpu *c = newCpu();
    if (c == NULL) {return 1;}

    printf("Acc: %d\n", c->A);
    freeCpu(c);

    return 0;
}