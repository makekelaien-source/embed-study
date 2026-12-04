#include "collect-samples.h"
#include "stats-equal.h"
#include <stdio.h>
int main(void)
{
    const enum DeviceState states[]={BOOT,IDLE,RUN,SAFE};
    const enum DeviceEvent events[]={READY,START,STOP,FAULT,RESET};
    const enum DeviceState expected[4][5]={
        {IDLE,BOOT,BOOT,SAFE,BOOT},
        {IDLE,RUN,IDLE,SAFE,IDLE},
        {RUN,RUN,IDLE,SAFE,RUN},
        {SAFE,SAFE,SAFE,SAFE,BOOT}
    };
    for(int i=0;i<4;++i) for(int j=0;j<5;++j) {
        enum DeviceState got=device_step(states[i],events[j]);
        if(got!=expected[i][j]) { printf("STATE_FAIL i=%d j=%d\n",i,j); return 1; }
    }
    puts("STATE_MATRIX=PASS combinations=20");
    const int valid[]={42};
    const int invalid[]={-999};
    const int mixed[]={42,-999,18};
    const struct SampleStats old={2,1,30,15.0f};
    const struct {
        const char *name;
        enum DeviceState state;
        const int *samples;
        int count;
        enum CollectResult status;
        struct SampleStats expected;
    } cases[]={
        {"BOOT_valid",BOOT,valid,1,COLLECT_INACTIVE,{2,1,30,15.0f}},
        {"IDLE_valid",IDLE,valid,1,COLLECT_INACTIVE,{2,1,30,15.0f}},
        {"SAFE_valid",SAFE,valid,1,COLLECT_INACTIVE,{2,1,30,15.0f}},
        {"IDLE_empty",IDLE,valid,0,COLLECT_INACTIVE,{2,1,30,15.0f}},
        {"RUN_empty",RUN,valid,0,COLLECT_NO_DATA,{0,0,0,0}},
        {"RUN_invalid",RUN,invalid,1,COLLECT_NO_DATA,{0,1,0,0}},
        {"RUN_valid",RUN,valid,1,COLLECT_OK,{1,0,42,42.0f}},
        {"RUN_mixed",RUN,mixed,3,COLLECT_OK,{2,1,60,30.0f}}
    };
    for(int i=0;i<8;++i) {
        struct SampleStats report=old;
        enum CollectResult got=collect_samples(cases[i].state,cases[i].samples,cases[i].count,&report);
        if(got!=cases[i].status || !sample_stats_equal(report,cases[i].expected)) {
            printf("COLLECT_FAIL %s\n",cases[i].name);return 1;
        }
        printf("%s PASS status=%d report=(%d,%d,%d,%.6g)\n",cases[i].name,got,report.valid_count,report.invalid_count,report.sum,(double)report.average);
    }
    puts("COLLECT_CONTRACTS=PASS cases=8");
    return 0;
}
