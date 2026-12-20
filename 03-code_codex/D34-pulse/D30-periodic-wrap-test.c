/* Teacher tests: wrap, threshold and declared period endpoints. */
#include "D30-periodic-types.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    struct periodic_job jobs[3] = {{UINT32_MAX - 4u, 10u}, {0u, 1u}, {77u, 100000u}};
    const struct step {
        unsigned int object;
        uint32_t now;
        int expected;
        uint32_t expected_last;
    } steps[] = {
        {0, UINT32_MAX, 0, UINT32_MAX - 4u},
        {0, 3, 0, UINT32_MAX - 4u},
        {0, 4, 0, UINT32_MAX - 4u},
        {0, 5, 1, 5}, {0, 6, 0, 5}, {0, 25, 1, 25},
        {1, 0, 0, 0}, {1, 1, 1, 1}, {1, 1, 0, 1},
        {2, 100076, 0, 77}, {2, 100077, 1, 100077},
        {2, 100077, 0, 100077}
    };
    unsigned int failures = 0;
    for (unsigned int i = 0; i < sizeof steps / sizeof steps[0]; ++i) {
        struct periodic_job before[3] = {jobs[0], jobs[1], jobs[2]};
        unsigned int k = steps[i].object;
        int result = periodic_take(&jobs[k], steps[i].now);
        int ok = result == steps[i].expected && jobs[k].last_ms == steps[i].expected_last;
        for (unsigned int j = 0; j < 3; ++j) {
            if (jobs[j].period_ms != before[j].period_ms) { ok = 0; }
            if (j != k && jobs[j].last_ms != before[j].last_ms) { ok = 0; }
        }
        printf("step=%u job=%u now=%" PRIu32 " result=%d last=%" PRIu32 " %s\n",
               i + 1, k, steps[i].now, result, jobs[k].last_ms, ok ? "PASS" : "FAIL");
        if (!ok) { ++failures; }
    }
    printf("12 steps, failures=%u\n", failures);
    return failures == 0 ? 0 : 1;
}
