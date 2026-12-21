#include "D30-periodic-types.h"
#include <stdio.h>

int main(void)
{
    struct periodic_job b = {4294967290u, 10u};
    int first = periodic_take(&b, 2u);
    int second = periodic_take(&b, 7u);
    printf("%d %d %u\n", first, second, b.last_ms);
    return 0;
}
