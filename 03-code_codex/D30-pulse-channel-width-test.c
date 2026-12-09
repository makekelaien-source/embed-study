/* Teacher verification: both channel configurations, both phases and no state changes. */
#include "D30-pulse-channel.h"
#include <stdio.h>

int main(void)
{
    struct pulse_channel channels[2] = {
        {{0u, 500u}, {1000u, 1500u}, PULSE_FIRST},
        {{0u, 750u}, {1750u, 1250u}, PULSE_FIRST}
    };
    unsigned int failures = 0u;
    for (unsigned int i = 0u; i < 2u; ++i) {
        for (unsigned int p = 0u; p < 2u; ++p) {
            channels[i].phase = (enum pulse_phase)p;
            uint32_t actual = pulse_channel_width(&channels[i]);
            int ok = actual == channels[i].width_us[p] &&
                     channels[i].phase == (enum pulse_phase)p &&
                     channels[i].timer.last_ms == 0u &&
                     channels[i].timer.period_ms == (i == 0u ? 500u : 750u) &&
                     channels[i].width_us[0] == (i == 0u ? 1000u : 1750u) &&
                     channels[i].width_us[1] == (i == 0u ? 1500u : 1250u);
            printf("channel=%u phase=%u width_us=%u %s\n", i, p,
                   (unsigned int)actual, ok ? "PASS" : "FAIL");
            if (!ok) { ++failures; }
        }
    }
    return failures == 0u ? 0 : 1;
}
