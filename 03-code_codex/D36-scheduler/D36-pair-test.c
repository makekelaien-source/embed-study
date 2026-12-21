#include "D36-pair.h"
#include <stdio.h>

int main(void)
{
    struct task a = {{100, 10}, 0, 99};
    struct task b = {{100, 15}, 0, 99};
    const unsigned rows[][7] = {
        {110,1,0,110,0,0,100},
        {115,0,0,110,1,0,115},
        {130,1,1,130,1,0,130},
        {130,0,0,130,0,0,130},
        {145,1,0,140,1,0,145}
    };
    int fails = 0;
    for (unsigned i = 0; i < 5; ++i) {
        const unsigned *r = rows[i];
        check_pair(&a, &b, r[0]);
        printf("%u %d %u %u %d %u %u\n", r[0], a.run, a.skipped, a.timer.last_ms,
               b.run, b.skipped, b.timer.last_ms);
        if (a.run != (int)r[1] || a.skipped != r[2] || a.timer.last_ms != r[3] ||
            b.run != (int)r[4] || b.skipped != r[5] || b.timer.last_ms != r[6] ||
            a.timer.period_ms != 10 || b.timer.period_ms != 15) ++fails;
    }
    return fails;
}
