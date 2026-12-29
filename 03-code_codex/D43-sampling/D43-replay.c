#include "sampler.h"
#include "frame.h"
#include <stdio.h>

int main(void)
{
    struct sampler s = {{90, 10}, 0, 0, 0};
    Report r = {0};
    unsigned check[] = {100, 137, 140, 150};
    unsigned finish[] = {104, 139, 146, 153};
    unsigned value[] = {210, 4092, 300, 4092};
    for (unsigned i = 0; i < 4; ++i) {
        if (!start_if_due(&s, check[i])) return 1;
        Sample a = {s.round, value[i]}, b = {s.round, 0};
        finish_round(s.round, finish[i] - s.started_ms, a, b, &r);
        printf("%u %u %u %u %u %u\n", s.round, s.skipped,
               r.accepted, r.faults, r.a, r.b);
    }
    return 0;
}
