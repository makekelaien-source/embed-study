#include "stamp.h"
#include <stdio.h>

int main(void)
{
    TimedReport t = {0};
    const unsigned cases[][8] = {
        {1, 4, 210, 102, 1, 0, 210, 102},
        {2, 2, 4092, 138, 2, 0, 4092, 138},
        {3, 6, 300, 142, 2, 1, 4092, 138},
        {4, 3, 4092, 152, 3, 1, 4092, 152},
        {5, 6, 101, 162, 3, 2, 4092, 152},
        {6, 7, 102, 172, 3, 3, 4092, 152},
        {7, 4, 4092, 182, 4, 3, 4092, 182}
    };
    int failures = 0;
    for (unsigned i = 0; i < 7; ++i) {
        const unsigned *c = cases[i];
        Sample a = {c[0], c[2]}, b = {c[0], 0};
        finish_timed(c[0], c[1], a, b, c[3], &t);
        printf("%u %u %u %u %u %u\n", c[0], t.report.accepted,
               t.report.faults, t.report.a, t.report.b, t.sampled_ms);
        if (t.report.accepted != c[4] || t.report.faults != c[5] ||
            t.report.a != c[6] || t.report.b != 0 || t.sampled_ms != c[7])
            ++failures;
    }
    return failures;
}
