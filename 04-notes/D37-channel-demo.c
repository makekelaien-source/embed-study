#include <stdint.h>
#include <stdio.h>

int main(void)
{
    const uint32_t enable = 0x11u;
    const uint32_t compare[] = {1200u, 1800u};
    const uint32_t route[] = {1u, 0u};
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t mask = 1u << (4u * i);
        int active = (enable & mask) != 0u;
        printf("%u %lu %d %lu\n", i + 1u, (unsigned long)compare[i],
               active, (unsigned long)route[i]);
    }
    return 0;
}
