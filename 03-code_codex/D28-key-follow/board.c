#include "key_io.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000u)
#define GPIOA_PUPDR   (*(volatile uint32_t *)0x4002000cu)
#define GPIOB_MODER   (*(volatile uint32_t *)0x40020400u)
#define GPIOB_OTYPER  (*(volatile uint32_t *)0x40020404u)

int main(void)
{
    RCC_AHB1ENR |= 3u;
    (void)RCC_AHB1ENR;
    GPIOA_MODER &= ~3u;
    GPIOA_PUPDR = (GPIOA_PUPDR & ~3u) | 1u;
    GPIOB_BSRR = 1u << 22;
    GPIOB_OTYPER &= ~(1u << 6);
    GPIOB_MODER = (GPIOB_MODER & ~(3u << 12)) | (1u << 12);
    run_key_loop();
    for (;;) {
    }
}
