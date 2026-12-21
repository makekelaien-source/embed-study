#include <stdio.h>
#include "D30-periodic-types.h"

int periodic_report(struct periodic_job *job,
    uint32_t now_ms,uint32_t *skipped){
    if (job->last_ms - now_ms >= job->period_ms)
    {
        skipped = (now_ms-job->last_ms) / job->period_ms;
        job->last_ms += (skipped * job->period_ms);
        return 1;
    }
    return 0;
    }