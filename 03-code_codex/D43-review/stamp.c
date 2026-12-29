#include "stamp.h"

void finish_timed(unsigned current, unsigned elapsed,
                Sample a, Sample b, unsigned sampled_ms,
                TimedReport *out){
    unsigned c = out->report.accepted;
    finish_round(current,elapsed,a,b,&out->report);
    if (out->report.accepted-c == 1)
    {
        out->sampled_ms = sampled_ms;
    }
}