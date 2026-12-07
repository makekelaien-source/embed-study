#include <stdio.h>
int main(void)
{
    const unsigned int idr = 0x0020u;
    const unsigned int raw = idr & (1u << 5);
    const unsigned int level = raw != 0u;
    printf("raw=%u level=%u\n", raw, level);
    return !(raw == 32u && level == 1u);
}
