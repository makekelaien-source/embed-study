#include "frame.h"
#include <stdio.h>

int main(void)
{
    Report r = {0};
    unsigned elapsed[] = {5, 6, 6};
    unsigned values[] = {4092, 300, 301};
    for (unsigned i = 0; i < 3; ++i) {
        unsigned n = 9 + i;
        Sample a = {n, values[i]}, b = {n, 0};
        finish_round(n, elapsed[i], a, b, &r);
        printf("%u %u %u %u %u\n", n, r.accepted, r.faults, r.a, r.b);
    }
    return 0;
}
