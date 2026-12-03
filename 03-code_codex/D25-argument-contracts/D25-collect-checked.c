#include "D25-collect-checked.h"
#include <stddef.h>

enum CollectResult collect_samples(enum DeviceState state, const int samples[],int count, struct SampleStats *out){
    struct SampleStats receive = {0};
    if (out == NULL || count < 0 )
    {
        return COLLECT_BAD_ARGUMENT;
    }else if (samples == NULL && count > 0)
    {
        return COLLECT_BAD_ARGUMENT;
    }
    
    
    if (state != RUN){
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
