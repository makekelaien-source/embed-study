#include "D36-pair.h"
#include <stdio.h>

int main(void)
{
    struct periodic_job a = {103, 10}, b = {103, 10};
    uint32_t times[] = {114, 123}, skipped;
    for (int i = 0; i < 2; ++i) {
        int ra = periodic_take(&a, times[i]);
        int rb = periodic_report(&b, times[i], &skipped);
        printf("%u %d %u %d %u\n", times[i], ra, a.last_ms, rb, b.last_ms);
    }
    return 0;
}
