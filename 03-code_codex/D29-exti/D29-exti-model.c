#include "exti_demo.h"

/* Ordinary RAM model, not the MCU EXTI->PR register. */
unsigned int simulated_pr = 0u;
volatile unsigned int exti0_count = 0u;

int exti0_pending(void)
{
    return (simulated_pr & 1u) != 0u;
}

void exti0_acknowledge(void)
{
    /* Simulate the RESULT of sending a bit-0 W1C command to hardware. */
    simulated_pr &= ~1u;
}
