/* Teacher acceptance: original nine continuous calls, unchanged student cores. */
#include "D30-pwm-app.h"
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    struct periodic_job jobs[2] = {{0u, 500u}, {0u, 750u}};
    uint32_t pulses[2] = {1000u, 1750u};
    const struct step {
        uint32_t now, p0, p1, last0, last1;
    } steps[] = {
        {499, 1000, 1750, 0, 0},
        {500, 1500, 1750, 500, 0},
        {749, 1500, 1750, 500, 0},
        {750, 1500, 1250, 500, 750},
        {1000, 1000, 1250, 1000, 750},
        {1500, 1500, 1750, 1500, 1500},
        {1501, 1500, 1750, 1500, 1500},
        {2400, 1000, 1250, 2400, 2400},
        {2401, 1000, 1250, 2400, 2400}
    };
    unsigned int failures = 0;
    for (unsigned int i = 0; i < sizeof steps / sizeof steps[0]; ++i) {
        pwm_app_step(jobs, pulses, steps[i].now);
        int ok = pulses[0] == steps[i].p0 && pulses[1] == steps[i].p1 &&
                 jobs[0].last_ms == steps[i].last0 && jobs[1].last_ms == steps[i].last1 &&
                 jobs[0].period_ms == 500u && jobs[1].period_ms == 750u;
        printf("step=%u now=%" PRIu32 " pulses=%" PRIu32 "/%" PRIu32
               " last=%" PRIu32 "/%" PRIu32 " %s\n",
               i + 1, steps[i].now, pulses[0], pulses[1],
               jobs[0].last_ms, jobs[1].last_ms, ok ? "PASS" : "FAIL");
        if (!ok) { ++failures; }
    }
    printf("9 steps, 54 value checks, failures=%u\n", failures);
    return failures == 0 ? 0 : 1;
}
