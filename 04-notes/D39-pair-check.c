#include <assert.h>
#include "D39-pwm-pair.h"

static void check(PwmPair pair, uint32_t a, uint32_t b, uint8_t pending)
{
    assert(pair.requested_a == 1200 && pair.requested_b == 1800);
    assert(pair.preload_a == a && pair.preload_b == b);
    assert(pair.pending == pending);
}

int main(void)
{
    PwmPair initial = {1200, 1800, 1500, 1500, 1};
    PwmPair pair = initial;
    pair.pending = 0;
    try_stage_pair(18400, &pair);
    check(pair, 1500, 1500, 0);

    pair = initial;
    try_stage_pair(19199, &pair);
    check(pair, 1200, 1800, 0);

    pair = initial;
    try_stage_pair(19200, &pair);
    check(pair, 1500, 1500, 1);

    pair = initial;
    try_stage_pair(19600, &pair);
    check(pair, 1500, 1500, 1);
    try_stage_pair(100, &pair);
    check(pair, 1200, 1800, 0);
    return 0;
}
