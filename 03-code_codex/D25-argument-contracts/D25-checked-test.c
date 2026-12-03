#include "D25-collect-checked.h"
#include "stats-equal.h"
#include <stddef.h>
#include <stdio.h>
int main(void)
{
    const int valid[]={42};
    const int invalid[]={-999};
    const int mixed[]={42,-999,18};
    const struct SampleStats old={2,1,30,15.0f};
    const struct {
        const char *name;
        enum DeviceState state;
        const int *samples;
        int count;
        int has_out;
        enum CollectResult expected_status;
        struct SampleStats expected;
    } cases[]={
        {"BOOT_valid",BOOT,valid,1,1,COLLECT_INACTIVE,{2,1,30,15}},
        {"IDLE_valid",IDLE,valid,1,1,COLLECT_INACTIVE,{2,1,30,15}},
        {"SAFE_valid",SAFE,valid,1,1,COLLECT_INACTIVE,{2,1,30,15}},
        {"IDLE_empty_array",IDLE,valid,0,1,COLLECT_INACTIVE,{2,1,30,15}},
        {"RUN_empty_array",RUN,valid,0,1,COLLECT_NO_DATA,{0,0,0,0}},
        {"RUN_invalid",RUN,invalid,1,1,COLLECT_NO_DATA,{0,1,0,0}},
        {"RUN_valid",RUN,valid,1,1,COLLECT_OK,{1,0,42,42}},
        {"RUN_mixed",RUN,mixed,3,1,COLLECT_OK,{2,1,60,30}},
        {"RUN_negative_count",RUN,valid,-1,1,COLLECT_BAD_ARGUMENT,{2,1,30,15}},
        {"IDLE_negative_count",IDLE,valid,-1,1,COLLECT_BAD_ARGUMENT,{2,1,30,15}},
        {"RUN_missing_input",RUN,NULL,2,1,COLLECT_BAD_ARGUMENT,{2,1,30,15}},
        {"IDLE_missing_input",IDLE,NULL,2,1,COLLECT_BAD_ARGUMENT,{2,1,30,15}},
        {"RUN_missing_output",RUN,valid,1,0,COLLECT_BAD_ARGUMENT,{2,1,30,15}},
        {"IDLE_both_null_empty",IDLE,NULL,0,0,COLLECT_BAD_ARGUMENT,{2,1,30,15}},
        {"RUN_empty_null",RUN,NULL,0,1,COLLECT_NO_DATA,{0,0,0,0}},
        {"IDLE_empty_null",IDLE,NULL,0,1,COLLECT_INACTIVE,{2,1,30,15}}
    };
    const int total=(int)(sizeof cases/sizeof cases[0]);
    for(int i=0;i<total;++i) {
        struct SampleStats report=old;
        struct SampleStats *out=cases[i].has_out?&report:NULL;
        enum CollectResult got=collect_samples(cases[i].state,cases[i].samples,cases[i].count,out);
        if(got!=cases[i].expected_status || !sample_stats_equal(report,cases[i].expected)) {
            printf("FAIL %s status=%d expected=%d report=(%d,%d,%d,%.6g)\n",cases[i].name,got,cases[i].expected_status,report.valid_count,report.invalid_count,report.sum,(double)report.average);
            return 1;
        }
        if(valid[0]!=42 || invalid[0]!=-999 || mixed[0]!=42 || mixed[1]!=-999 || mixed[2]!=18) return 2;
        printf("PASS %s\n",cases[i].name);
    }
    printf("CHECKED_COLLECT=PASS cases=%d\n",total);
    return 0;
}
