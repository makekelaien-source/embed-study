#include "D30-pulse-channel.h"
#include <stdio.h>

void inspect(const struct pulse_channel *p)
{
    printf("%zu %zu\n", sizeof(p), sizeof(p[0]));
}

int main(void)
{
    struct pulse_channel ch[] = {
        {{0,500},  {1000,1500}, PULSE_FIRST},
        {{0,750},  {1750,1250}, PULSE_FIRST},
        {{0,2000}, {1200,1800}, PULSE_FIRST}
    };
    printf("%zu %zu\n", sizeof(ch), sizeof(ch[0]));
    inspect(ch);
}
