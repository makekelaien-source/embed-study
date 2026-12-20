#include "D30-pulse-channel.h"
#include <stdio.h>
void pulse_channel_step(struct pulse_channel *channel, uint32_t now_ms);
int main(void){
    struct pulse_channel ch[] = {
        {{0,500},  {1000,1500}, PULSE_FIRST},
        {{0,750},  {1750,1250}, PULSE_FIRST},
        {{0,2000}, {1200,1800}, PULSE_FIRST}
    };
    for (uint32_t t=0; t<=6000; ++t){
        for (unsigned i=0; i<3; ++i){
            pulse_channel_step(&ch[i], t);
            printf("%u %u %u %u\n", t, i, ch[i].timer.last_ms, ch[i].phase);
        }
    }
}
