#include "D30-periodic-types.h"
#include <stdio.h>

int periodic_report(struct periodic_job *job, uint32_t now_ms, uint32_t *skipped);

int main(void)
{
    struct periodic_job job = {103, 10};
    const uint32_t cases[][4] = {
        {112,0,0,103}, {113,1,0,113}, {145,1,2,143},
        {145,0,0,143}, {153,1,0,153}, {155,0,0,153},
        {7,1,0,4}, {3000000005u,1,299999999u,3000000000u}
    };
    int failures = 0;
    for (unsigned i = 0; i < 8; ++i) {
        if (i == 6) job.last_ms = 4294967290u;
        if (i == 7) job.last_ms = 0;
        uint32_t skipped = 99;
        int run = periodic_report(&job, cases[i][0], &skipped);
        printf("%u %d %u %u\n", cases[i][0], run, skipped, job.last_ms);
        if (run != (int)cases[i][1] || skipped != cases[i][2] ||
            job.last_ms != cases[i][3] || job.period_ms != 10) ++failures;
    }
    return failures;
}
