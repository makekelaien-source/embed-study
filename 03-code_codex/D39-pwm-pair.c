#include "D39-pwm-pair.h"

void try_stage_pair(uint32_t elapsed_us, PwmPair *pair){
    if ((20000-elapsed_us) <= 800 || pair->pending == 0)
    {
    }
    else{
        pair->preload_a=pair->requested_a;
        pair->preload_b=pair->requested_b;
        pair->pending = 0;
    }
    

}