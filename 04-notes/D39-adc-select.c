#include <stdint.h>

int main(void)
{
    uint32_t sqr1 = 0x00100000u;
    uint32_t sqr3 = 0x00000040u;

    sqr1 &= ~(0xFu << 20);
    sqr3 = (sqr3 & ~0x1Fu) | 1u;

    if (sqr1 != 0u || sqr3 != 0x41u) {
        return 1;
    }
    return 0;
}
