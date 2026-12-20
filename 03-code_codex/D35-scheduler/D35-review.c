#include "D34-update-all.h"
#include <stdio.h>

int main(void)
{
    struct pulse_channel ch[] = {
        {{0, 500},  {1000, 1500}, PULSE_FIRST},
        {{0, 750},  {1750, 1250}, PULSE_FIRST},
        {{0, 2000}, {1200, 1800}, PULSE_FIRST}
    };
    update_all(&ch[1], 1, 2000);
    for (size_t i = 0; i < 3; ++i)
        printf("%d %u\n", ch[i].phase, ch[i].timer.last_ms);
}
