#ifndef D29_EXTI_DEMO_H
#define D29_EXTI_DEMO_H
extern unsigned int simulated_pr;
extern volatile unsigned int exti0_count;
int exti0_pending(void);
void exti0_acknowledge(void);
void EXTI0_IRQHandler(void);
#endif
