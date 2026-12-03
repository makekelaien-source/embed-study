#include "D25-stats-case.h"
#include "stats-equal.h"
#include <stdio.h>
int run_stats_cases(const struct StatsCase cases[], int case_count)
{
    int failures=0;
    for (int i=0; i<case_count; ++i) {
        struct SampleStats got=summarize_samples(cases[i].samples,cases[i].count);
        struct SampleStats want=cases[i].expected;
        int equal=sample_stats_equal(got,want);
        printf("%s %s got=(%d,%d,%d,%.6g) want=(%d,%d,%d,%.6g)\n",
               cases[i].name,equal?"PASS":"FAIL",
               got.valid_count,got.invalid_count,got.sum,(double)got.average,
               want.valid_count,want.invalid_count,want.sum,(double)want.average);
        if (!equal) ++failures;
    }
    return failures;
}
