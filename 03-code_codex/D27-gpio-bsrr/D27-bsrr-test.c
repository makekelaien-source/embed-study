#include <stdio.h>
#include <limits.h>
_Static_assert(UINT_MAX == 0xffffffffu, "32-bit unsigned int required");
unsigned int bsrr_command(unsigned int pin, unsigned int level);

int main(void)
{
    unsigned int set = 1u, reset = 0x00010000u;
    for (unsigned int pin = 0; pin < 16u; ++pin) {
        for (unsigned int level = 0; level <= 1u; ++level) {
            unsigned int expected = level ? set : reset;
            unsigned int actual = bsrr_command(pin, level);
            if (actual != expected) {
                printf("pin=%u level=%u expected=%08X actual=%08X\n",
                       pin, level, expected, actual);
                return 1;
            }
        }
        set *= 2u;
        reset *= 2u;
    }
    puts("32 cases passed");
    return 0;
}
