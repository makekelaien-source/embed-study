#ifndef D43_STAMP_H
#define D43_STAMP_H
#include "frame.h"

typedef struct {
    Report report;
    unsigned sampled_ms;
} TimedReport;

void finish_timed(unsigned current, unsigned elapsed,
                  Sample a, Sample b, unsigned sampled_ms, TimedReport *out);
#endif
