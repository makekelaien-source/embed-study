#include "D30-periodic-types.h"
#include <stdio.h>

int main(void)
{
    struct periodic_job b = {81, 20};
    for (uint32_t saved_ms = 100; saved_ms <= 106; saved_ms += 6) {
        uint32_t clock_ms = saved_ms + 3;
        int run = periodic_take(&b, saved_ms);
        printf("%u %u %d %u\n", clock_ms, saved_ms, run, b.last_ms);
    }
    return 0;
}
