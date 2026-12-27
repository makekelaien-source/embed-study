#include "angle.h"
#include <stdio.h>

int main(void)
{
    const uint32_t limits[][2] = {
        {10,4080}, {100,3700}, {0,4095}, {200,203}, {400,400}, {800,200}
    };
    unsigned errors = 0, checked = 0;
    for (unsigned i = 0; i < 6u; ++i) {
        uint32_t low = limits[i][0], high = limits[i][1];
        for (uint32_t raw = 0; raw < 4096u; ++raw) {
            int got = knob_angle(raw, low, high);
            int ok;
            if (low >= high) ok = got == -1;
            else if (raw <= low) ok = got == 0;
            else if (raw >= high) ok = got == 180;
            else if (got < 0 || got > 180) ok = 0;
            else {
                int span = (int)(high - low);
                int residual = 360 * (int)(raw - low) - 2 * got * span;
                ok = -span <= residual && residual < span;
            }
            if (!ok && errors++ == 0u)
                printf("first: raw=%u low=%u high=%u got=%d\n",
                       (unsigned)raw, (unsigned)low, (unsigned)high, got);
            ++checked;
        }
    }
    printf("checked=%u errors=%u\n", checked, errors);
    return errors != 0u;
}
