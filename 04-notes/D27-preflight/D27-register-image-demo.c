/* Teacher example: ordinary PC variable, not a memory-mapped STM32 register. */
#include <stdio.h>

int main(void)
{
    const unsigned int original = 0xA5u;
    const unsigned int mask = 1u << 3;
    const unsigned int set = original | mask;
    const unsigned int cleared = set & ~mask;
    const int kept_other_bits = (set & ~mask) == (original & ~mask);
    printf("original=0x%02X mask=0x%02X set=0x%02X cleared=0x%02X others_kept=%d\n",
           original, mask, set, cleared, kept_other_bits);
    return !(set == 0xADu && cleared == original && kept_other_bits);
}
