#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t cr2 = 1u, sr = 0u, dr = 800u;
    cr2 |= 1u << 30;
    cr2 &= ~(1u << 30);
    sr |= 1u << 4;
    printf("%u %u %u\n", cr2, sr, dr);

    dr = 2048u;
    sr |= 1u << 1;
    printf("%u %u %u\n", cr2, sr, dr);

    if ((sr & (1u << 1)) != 0u) {
        uint32_t raw = dr;
        sr &= ~(1u << 1);
        printf("%u %u %u\n", cr2, sr, raw);
    }
    return 0;
}
