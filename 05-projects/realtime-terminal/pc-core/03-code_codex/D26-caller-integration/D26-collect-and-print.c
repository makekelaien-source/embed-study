#include "D26-caller.h"
#include "stdio.h"

enum CollectResult collect_and_print(
    enum DeviceState state, const int samples[], int count,struct SampleStats *report
){
    enum CollectResult timing =collect_samples(state,samples,count,report);
    /*3:outNULL||count<0/ out为NULL&&count>0
    2:state!=RUN
    RUN:1 合法有效，2 空或无效*/
    if (timing == 0)
    {
        printf("OK valid=%d invalid=%d sum=%d average=%.1f\n",report->valid_count,report->invalid_count,report->sum,report->average);
        return COLLECT_OK;
    }else if (timing == 1)
    {
        printf("NO_DATA valid=%d invalid=%d\n",report->valid_count,report->invalid_count);
        return COLLECT_NO_DATA;
    }else if (timing == 2)
    {
        printf("INACTIVE\n");
        return COLLECT_INACTIVE;
    }else {
        printf("BAD_ARGUMENT\n");
        return COLLECT_BAD_ARGUMENT;
    }
}