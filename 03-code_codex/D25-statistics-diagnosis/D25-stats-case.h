#ifndef D25_STATS_CASE_H
#define D25_STATS_CASE_H
#include "sample-stats.h"
struct StatsCase {
    const char *name;
    const int *samples;
    int count;
    struct SampleStats expected;
};
int run_stats_cases(const struct StatsCase cases[], int case_count);
#endif
