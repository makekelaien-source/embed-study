/* Teacher hardware/timebase scaffold. Links the student's periodic_take unchanged.
 * TIM3 channel logic runs internally. No GPIO is switched to alternate function.
 * No actuator or external PWM waveform is tested by this firmware.
 */
#include "D30-periodic-types.h"
#define REG32(a) (*(volatile uint32_t *)(a))
#define RCC_CR REG32(0x40023800u)
#define RCC_CFGR REG32(0x40023808u)
#define RCC_APB1ENR REG32(0x40023840u)
#define TIM3_CR1 REG32(0x40000400u)
#define TIM3_SR REG32(0x40000410u)
#define TIM3_EGR REG32(0x40000414u)
#define TIM3_CCMR1 REG32(0x40000418u)
#define TIM3_CCER REG32(0x40000420u)
#define TIM3_PSC REG32(0x40000428u)
#define TIM3_ARR REG32(0x4000042cu)
#define TIM3_CCR1 REG32(0x40000434u)
#define TIM3_CCR2 REG32(0x40000438u)
#define SYST_CSR REG32(0xe000e010u)
#define SYST_RVR REG32(0xe000e014u)
#define SYST_CVR REG32(0xe000e018u)

volatile uint32_t milliseconds = 0u;
volatile uint32_t demo_ready = 0u;
volatile uint32_t clock_error = 0u;
volatile uint32_t loop_count = 0u;

/* Teacher observation values, published every 100ms using an even sequence. */
volatile uint32_t observation[10];
volatile uint32_t observation_hold_request = 0u;
volatile uint32_t observation_hold_ack = 0u;

void SysTick_Handler(void)
{
    milliseconds++;
}

int main(void)
{
    struct periodic_job a = {0u, 500u};
    struct periodic_job b = {0u, 750u};
    struct periodic_job publish = {0u, 100u};
    uint32_t a_count = 0u;
    uint32_t b_count = 0u;
    __asm volatile ("cpsid i" ::: "memory");
    /* Reset clock: HSI16 on/ready, SWS=HSI, AHB/APB dividers all /1.
     * Refuse to proceed if the real configuration differs. */
    if ((RCC_CR & 3u) != 3u || (RCC_CFGR & 0xfcfcu) != 0u) {
        clock_error = 1u;
        for (;;) { }
    }
    RCC_APB1ENR |= 1u << 1;
    (void)RCC_APB1ENR;
    TIM3_CR1 = 0u;
    TIM3_PSC = 15u;
    TIM3_ARR = 19999u;
    TIM3_CCMR1 = 0x6868u; /* PWM1 and preload for channels 1 and 2. */
    TIM3_CCER = 0x11u;
    TIM3_CCR1 = 1000u;
    TIM3_CCR2 = 1750u;
    TIM3_CR1 = 1u << 7; /* ARR preload. */
    TIM3_EGR = 1u; /* Initial load before starting counter. */
    TIM3_SR = 0u;
    TIM3_CR1 |= 1u;
    SYST_RVR = 15999u;
    SYST_CVR = 0u;
    SYST_CSR = 7u; /* core clock, interrupt, enable */
    demo_ready = 1u;
    __asm volatile ("cpsie i" ::: "memory");
    for (;;) {
        uint32_t now = milliseconds;
        observation_hold_ack = observation_hold_request != 0u ? 1u : 0u;
        if (periodic_take(&a, now) != 0) {
            a_count++;
            TIM3_CCR1 = (a_count & 1u) != 0u ? 1500u : 1000u;
        }
        if (periodic_take(&b, now) != 0) {
            b_count++;
            TIM3_CCR2 = (b_count & 1u) != 0u ? 1250u : 1750u;
        }
        if (periodic_take(&publish, now) != 0 && observation_hold_request == 0u) {
            observation[0]++;
            observation[1] = now;
            observation[2] = a_count;
            observation[3] = b_count;
            observation[4] = a.last_ms;
            observation[5] = b.last_ms;
            observation[6] = TIM3_CCR1;
            observation[7] = TIM3_CCR2;
            observation[8] = loop_count;
            observation[9] = TIM3_SR;
            observation[0]++;
        }
        loop_count++;
    }
}
