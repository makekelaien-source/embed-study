#include <stdio.h>
#include <stdint.h>

int main(void)
{
    const uint32_t input_hz = 8000000u;
    const uint32_t prescaler = 7u;
    const uint32_t reload = 19999u;
    const uint32_t compare = 1500u;
    const uint32_t tick_hz = input_hz / (prescaler + 1u);
    uint32_t high_ticks = 0u;
    for (uint32_t counter = 0; counter <= reload; ++counter) {
        if (counter < compare) {
            ++high_ticks;
        }
    }
    printf("%lu %lu %lu\n", (unsigned long)tick_hz,
           (unsigned long)(reload + 1u), (unsigned long)high_ticks);
    return 0;
}
