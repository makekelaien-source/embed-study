/* Teacher support: no HAL, no clock reconfiguration, no C++ constructors. */
#include <stdint.h>
void SystemInit(void)
{
    /* Vector table of this Flash image. */
    *(volatile uint32_t *)0xE000ED08u = 0x08000000u;
}
void __libc_init_array(void)
{
    /* This freestanding C-only example uses no constructors or C library. */
}
