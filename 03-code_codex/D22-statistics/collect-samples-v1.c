#include "collect-samples.h"

enum CollectResult collect_samples(enum DeviceState state, const int samples[],int count, struct SampleStats *out){
    struct SampleStats receive = {0};
    if (count <= 0)
    {
        out = &receive;
        return COLLECT_NO_DATA;
    }else if (state != RUN){
        return COLLECT_INACTIVE;
    }else {
        receive = summarize_samples(samples,count);
        out = &receive;
        if (receive.valid_count == 0)
        {
            return COLLECT_NO_DATA;
        }
        return COLLECT_OK;
    }
}