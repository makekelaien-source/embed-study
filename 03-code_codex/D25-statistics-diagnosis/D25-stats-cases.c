#include "D25-stats-case.h"
#include <stdio.h>
int main(void)
{
    const int first[]={12,24};
    const int second[]={9};
    const int invalid[]={-999};
    const struct StatsCase cases[]={
        {"first_batch",first,2,{2,0,36,18.0f}},
        {"second_batch",second,1,{1,0,9,9.0f}},
        {"empty_batch",first,0,{0,0,0,0.0f}},
        {"invalid_only",invalid,1,{0,1,0,0.0f}}
    };
    int failures=run_stats_cases(cases,4);
    printf("failures=%d\n",failures);
    return failures!=0;
}
