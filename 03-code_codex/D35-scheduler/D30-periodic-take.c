#include "D30-periodic-types.h"

int periodic_take(struct periodic_job *job, uint32_t now_ms){
    if (now_ms - job->last_ms >= job->period_ms)
    {
        job->last_ms = now_ms;
        return 1;
    }
    return 0;
}/*周期到了，更新last*/