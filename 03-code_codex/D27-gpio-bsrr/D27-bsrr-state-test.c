#include <stdio.h>

unsigned int bsrr_command(unsigned int pin, unsigned int level);

/* PC model for a command targeting one pin on a 16-bit GPIO port. */
static unsigned int apply_command(unsigned int old_odr, unsigned int command)
{
    unsigned int set_bits = command & 0xFFFFu;
    unsigned int clear_bits = command >> 16;
    return (old_odr | set_bits) & ~clear_bits;
}

int main(void)
{
    const unsigned int old_odr = 0x0088u;
    const unsigned int clear7 = bsrr_command(7u, 0u);
    const unsigned int set7 = bsrr_command(7u, 1u);
    const unsigned int after_clear = apply_command(old_odr, clear7);
    const unsigned int after_set = apply_command(after_clear, set7);
    printf("before=%04X after_clear=%04X after_set=%04X\n",
           old_odr, after_clear, after_set);
    return !(after_clear == 0x0008u && after_set == old_odr &&
             apply_command(0xFFFFu, clear7) == 0xFF7Fu &&
             apply_command(0u, set7) == 0x0080u);
}
