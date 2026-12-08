#include <key_filter.h>

int key_stable_level
(struct  key_filter *filter,unsigned int now_ms, int raw){
    if (now_ms - filter->since_ms >= 10 && filter->candidate == raw)
    {
        filter->stable = raw;
    }
    else if(filter->candidate == raw)
    {
    }else{
        filter->candidate = raw;
        filter->since_ms = now_ms;
    }
    return filter->stable;
}