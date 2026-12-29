#ifndef D43_SAMPLER_H
#define D43_SAMPLER_H

#include "D30-periodic-types.h"

struct sampler {
    struct periodic_job timer;
    uint32_t round;
    uint32_t started_ms;
    uint32_t skipped;
};

int periodic_report(struct periodic_job *job, uint32_t now_ms, uint32_t *skipped);
int start_if_due(struct sampler *s, uint32_t now_ms);

#endif
