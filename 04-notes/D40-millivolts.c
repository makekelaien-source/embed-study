#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t raw = 2047u;
    uint32_t a = raw / 4095u * 3300u;
    uint32_t b = raw * 3300u / 4095u;
    uint32_t c = (raw * 3300u + 2047u) / 4095u;
    printf("%u %u %u\n", (unsigned)a, (unsigned)b, (unsigned)c);
    return 0;
}
