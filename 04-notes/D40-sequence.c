#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t sqr3 = 0x41u;
    uint32_t sqr1 = 0u;
    uint32_t first = sqr3 & 0x1Fu;
    uint32_t second = (sqr3 >> 5) & 0x1Fu;
    uint32_t count = ((sqr1 >> 20) & 0xFu) + 1u;
    printf("%u %u %u\n", (unsigned)count, (unsigned)first, (unsigned)second);
    sqr1 = 1u << 20;
    count = ((sqr1 >> 20) & 0xFu) + 1u;
    printf("%u %u %u\n", (unsigned)count, (unsigned)first, (unsigned)second);
    return 0;
}
