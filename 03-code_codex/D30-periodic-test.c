/* Teacher acceptance harness. Student implementation is linked unchanged. */
#include "D30-periodic-types.h"
#include <stdio.h>

struct test_step {
    unsigned int object;
    uint32_t now;
    int expected;
    uint32_t a_last;
    uint32_t b_last;
};

int main(void)
{
    struct periodic_job jobs[2] = {{0, 10}, {0, 20}};
    const struct test_step steps[] = {
        {0, 9, 0, 0, 0}, {1, 9, 0, 0, 0},
        {0, 10, 1, 10, 0}, {1, 10, 0, 10, 0},
        {1, 20, 1, 10, 20}, {0, 35, 1, 35, 20},
        {1, 35, 0, 35, 20}, {0, 36, 0, 35, 20},
        {1, 40, 1, 35, 40}
    };
    unsigned int failures = 0;
    for (unsigned int i = 0; i < sizeof steps / sizeof steps[0]; ++i) {
        int result = periodic_take(&jobs[steps[i].object], steps[i].now);
        int ok = result == steps[i].expected &&
                 jobs[0].last_ms == steps[i].a_last &&
                 jobs[1].last_ms == steps[i].b_last &&
                 jobs[0].period_ms == 10 && jobs[1].period_ms == 20;
        printf("step=%u result=%d a_last=%u b_last=%u %s\n", i + 1,
               result, (unsigned int)jobs[0].last_ms,
               (unsigned int)jobs[1].last_ms, ok ? "PASS" : "FAIL");
        if (!ok) { ++failures; }
    }
    printf("9 steps, 45 value checks, failures=%u\n", failures);
    return failures == 0 ? 0 : 1;
}
