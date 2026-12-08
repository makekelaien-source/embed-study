/* Teacher volatile demonstration; PA0 input only, no actuator outputs. */
#include <stdint.h>
#define REG32(address) (*(volatile uint32_t *)(address))
#define RCC_AHB1ENR REG32(0x40023830u)
#define RCC_APB2ENR REG32(0x40023844u)
#define GPIOA_MODER REG32(0x40020000u)
#define GPIOA_PUPDR REG32(0x4002000cu)
#define SYSCFG_EXTICR1 REG32(0x40013808u)
#define EXTI_IMR REG32(0x40013c00u)
#define EXTI_RTSR REG32(0x40013c08u)
#define EXTI_FTSR REG32(0x40013c0cu)
#define EXTI_PR REG32(0x40013c14u)
#define NVIC_ISER0 REG32(0xe000e100u)
#define NVIC_ICPR0 REG32(0xe000e280u)

volatile uint32_t irq_count = 0u;
volatile uint32_t seen_count = 0u;
volatile uint32_t loop_count = 0u;
volatile uint32_t demo_ready = 0u;

void EXTI0_IRQHandler(void)
{
    if ((EXTI_PR & 1u) != 0u) {
        EXTI_PR = 1u;
        irq_count++;
    }
}

int main(void)
{
    __asm volatile ("cpsid i" ::: "memory");
    RCC_AHB1ENR |= 1u;
    (void)RCC_AHB1ENR;
    RCC_APB2ENR |= 1u << 14;
    (void)RCC_APB2ENR;
    GPIOA_MODER &= ~3u;
    GPIOA_PUPDR = (GPIOA_PUPDR & ~3u) | 1u;
    EXTI_IMR &= ~1u;
    SYSCFG_EXTICR1 &= ~15u;
    EXTI_RTSR |= 1u;
    EXTI_FTSR |= 1u;
    EXTI_PR = 1u;
    NVIC_ICPR0 = 1u << 6;
    EXTI_IMR |= 1u;
    NVIC_ISER0 = 1u << 6;
    __asm volatile ("cpsie i" ::: "memory");
    demo_ready = 1u;
    for (;;) {
        seen_count = irq_count;
        loop_count++;
    }
}
