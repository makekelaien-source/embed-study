#include "sample.h"
#include <stdio.h>

int main(void)
{
    uint32_t start[] = {100u,100u,100u,100u,4294967293u,4294967293u,100u,100u};
    uint32_t now[] = {105u,105u,106u,107u,2u,3u,107u,106u};
    int ready[] = {0,1,1,0,1,1,1,0};
    int expected[] = {WAIT,READ,TIMEOUT,TIMEOUT,READ,TIMEOUT,TIMEOUT,TIMEOUT};
    int errors = 0;
    for (unsigned i = 0; i < 8u; ++i) {
        int got = decide_sample(start[i], now[i], ready[i]);
        printf("%u got=%d expected=%d\n", i + 1u, got, expected[i]);
        if (got != expected[i]) ++errors;
    }
    return errors;
}
