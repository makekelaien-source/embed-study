#ifndef D36_PAIR_H
#define D36_PAIR_H
#include "D30-periodic-types.h"

struct task {
    struct periodic_job timer;
    int run;
    uint32_t skipped;
};

int periodic_report(struct periodic_job *job, uint32_t now_ms, uint32_t *skipped);
void check_pair(struct task *a, struct task *b, uint32_t now_ms);
#endif
