#ifndef D39_PWM_PAIR_H
#define D39_PWM_PAIR_H

#include <stdint.h>

enum {
    PWM_PERIOD_US = 20000,
    PAIR_WRITE_MAX_US = 800
};

typedef struct {
    uint32_t requested_a;
    uint32_t requested_b;
    uint32_t preload_a;
    uint32_t preload_b;
    uint8_t pending;
} PwmPair;

void try_stage_pair(uint32_t elapsed_us, PwmPair *pair);

#endif
