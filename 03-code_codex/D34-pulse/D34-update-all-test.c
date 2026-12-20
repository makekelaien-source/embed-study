#include "D34-update-all.h"
#include <stdio.h>
#define pulse_channel_step student_step
#include "D34-pulse-channel-step.c"
#undef pulse_channel_step

static struct pulse_channel *first;
static size_t limit, calls;
static uint32_t stamp;
static int failures;
void pulse_channel_step(struct pulse_channel *channel, uint32_t now_ms){
    if(calls>=limit || channel!=first+calls || now_ms!=stamp){
        ++failures;
    } else {
        student_step(channel,now_ms);
    }
    ++calls;
}
int main(void){
    const struct pulse_channel base[]={
        {{0,500},{1000,1500},PULSE_FIRST},
        {{0,750},{1750,1250},PULSE_FIRST},
        {{0,2000},{1200,1800},PULSE_FIRST}
    };
    const struct trial {size_t start,n;uint32_t t;unsigned mask;} cases[]={
        {0,0,2000,0},{0,2,2000,3},{0,3,750,3},{0,3,2000,7},{1,1,2000,2}};
    for(size_t k=0;k<sizeof cases/sizeof cases[0];k++){
        struct pulse_channel ch[]={base[0],base[1],base[2]};
        struct trial s=cases[k];
        first=ch+s.start; limit=s.n; calls=0; stamp=s.t;
        int before=failures;
        update_all(first,limit,stamp);
        failures+=calls!=limit;
        for(unsigned i=0;i<3;i++){
            unsigned changed=(s.mask>>i)&1u;
            failures+=ch[i].phase!=changed || ch[i].timer.last_ms!=(changed?s.t:0)
                  || ch[i].timer.period_ms!=base[i].timer.period_ms
                  || ch[i].width_us[0]!=base[i].width_us[0] || ch[i].width_us[1]!=base[i].width_us[1];
        }
        printf("case %zu %s\n",k+1,before==failures?"PASS":"FAIL");
    }
    return failures!=0;
}
