#ifndef D30_PERIODIC_TYPES_H
#define D30_PERIODIC_TYPES_H

#include <stdint.h>

/* Teacher-provided types; student implements periodic_take in the .c file. */
struct periodic_job {
    uint32_t last_ms;
    uint32_t period_ms;
};

int periodic_take(struct periodic_job *job, uint32_t now_ms);
int plan_C(struct periodic_job *job, uint32_t now_ms);
#endif
