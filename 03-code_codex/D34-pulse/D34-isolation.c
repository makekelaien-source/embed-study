#include "D30-pulse-channel.h"
#include <stdio.h>
void pulse_channel_step(struct pulse_channel *channel, uint32_t now_ms);
int main(void){
    uint32_t times[]={499,500,750};
    for(int i=0;i<3;i++){
        for(int wrong=0;wrong<2;wrong++){
            struct pulse_channel a={{0,500},{1000,1500},PULSE_FIRST};
            struct pulse_channel b={{0,750},{1750,1250},PULSE_FIRST};
            pulse_channel_step(&a,times[i]);
            if(wrong) pulse_channel_step(&a,times[i]);
            else pulse_channel_step(&b,times[i]);
            printf("%u %s %d/%u %d/%u\n",times[i],wrong?"AA":"AB",
                   a.phase,a.timer.last_ms,b.phase,b.timer.last_ms);
        }
    }
}
