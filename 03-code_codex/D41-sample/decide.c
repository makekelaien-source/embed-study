#include "sample.h"

int decide_sample(uint32_t start_ms, uint32_t now_ms, int ready){
    if (now_ms - start_ms >= 6)
    {
        return TIMEOUT;
    }else{
        if (ready == 1)
        {
            return READ;
        }else {
            return WAIT;
        }
    }
}