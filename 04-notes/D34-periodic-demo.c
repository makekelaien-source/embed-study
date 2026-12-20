#include "D30-periodic-types.h"
#include <stdio.h>
#include <inttypes.h>

int main(void)
{
    struct periodic_job job = {100u, 10u};
    uint32_t samples[] = {109u, 113u, 120u, 123u};
    for (unsigned i = 0; i < 4; ++i) {
        int due = periodic_take(&job, samples[i]);
        printf("%" PRIu32 " %d %" PRIu32 "\n", samples[i], due, job.last_ms);
    }
    return 0;
}
