#include "D30-periodic-types.h"
#include <stdio.h>

int main(void)
{
    struct periodic_job a  = {90, 10};
    struct periodic_job b1 = {81, 20};
    struct periodic_job b2 = {81, 20};
    uint32_t clock_ms = 100;
    uint32_t saved_ms = clock_ms;

    if (periodic_take(&a, saved_ms)) {
        clock_ms += 3;
    }
    int run1 = periodic_take(&b1, clock_ms);
    int run2 = periodic_take(&b2, saved_ms);
    printf("%d %d\n", run1, run2);
    return 0;
}
