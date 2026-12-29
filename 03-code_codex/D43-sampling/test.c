#include "sampler.h"
#include <stdio.h>

int main(void)
{
    struct sampler s = {{90, 10}, 0, 0, 0};
    const struct {
        uint32_t now;
        int run;
        uint32_t last, round, started, skipped;
    } cases[] = {
        { 99, 0,  90, 0,   0, 0},
        {100, 1, 100, 1, 100, 0},
        {137, 1, 130, 2, 137, 2},
        {137, 0, 130, 2, 137, 0},
        {140, 1, 140, 3, 140, 0}
    };
    for (unsigned i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        int run = start_if_due(&s, cases[i].now);
        printf("%u %d %u %u %u %u\n", cases[i].now, run, s.timer.last_ms,
               s.round, s.started_ms, s.skipped);
        if (run != cases[i].run || s.timer.last_ms != cases[i].last ||
            s.round != cases[i].round || s.started_ms != cases[i].started ||
            s.skipped != cases[i].skipped || s.timer.period_ms != 10) {
            return 1;
        }
    }
    return 0;
}
