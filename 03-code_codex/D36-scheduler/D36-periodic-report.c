#include <stdio.h>
#include "D30-periodic-types.h"

int periodic_report(struct periodic_job *job,
    uint32_t now_ms,uint32_t *skipped){
    if (now_ms - job->last_ms >= job->period_ms)
    {
        *skipped = ((now_ms-job->last_ms) / job->period_ms) - 1;
        job->last_ms += ((*skipped + 1) * job->period_ms);
        return 1;
    }
    *skipped = 0;
    return 0;
    }