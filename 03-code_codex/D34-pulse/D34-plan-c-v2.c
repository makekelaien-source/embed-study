#include <stdio.h>
#include "D30-periodic-types.h"

int plan_C(struct periodic_job *job, uint32_t now_ms){
    if (now_ms - job->last_ms >= job->period_ms){
        if (job->last_ms % job->period_ms == 0)
        {
        }else{
            job->last_ms -= (job->last_ms % job->period_ms);
        }
        
        while ((now_ms - job->last_ms) / job->period_ms != 0)
        {
            job->last_ms += job->period_ms;
        }
        return 1;
    }return 0;
}
