#include <stdio.h>
/* Teacher fault injection: deliberately corrupts an inactive report. */
#include "collect-samples.h"

enum CollectResult collect_samples(enum DeviceState state, const int samples[],int count, struct SampleStats *out){
    struct SampleStats receive = {0};
    if (state != RUN){
        out->sum = -1234;
        fprintf(stderr, "INACTIVE_BAD_SUM=%d\n", out->sum);
        return COLLECT_INACTIVE;
    }else if (count <= 0)
    {
        *out = receive;
        return COLLECT_NO_DATA;
    }else {
        receive = summarize_samples(samples,count);
        *out = receive;
        if (receive.valid_count == 0)
        {
            return COLLECT_NO_DATA;
        }
        return COLLECT_OK;
    }
}