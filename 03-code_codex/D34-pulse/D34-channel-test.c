#include "D30-pulse-channel.h"
#include <stdio.h>
void pulse_channel_step(struct pulse_channel *channel, uint32_t now_ms);

static int check(struct pulse_channel *c, struct pulse_channel initial,
                 uint32_t last, enum pulse_phase phase){
    return c->timer.last_ms == last && c->phase == phase &&
        c->timer.period_ms == initial.timer.period_ms &&
        c->width_us[0] == initial.width_us[0] &&
        c->width_us[1] == initial.width_us[1] &&
        pulse_channel_width(c) == initial.width_us[phase];
}
int main(void){
    struct pulse_channel a0={{0,500},{1000,1500},PULSE_FIRST};
    struct pulse_channel b0={{0,750},{1750,1250},PULSE_FIRST};
    struct pulse_channel a=a0,b=b0;
    const struct sample {uint32_t now,la,lb; enum pulse_phase pa,pb;} cases[]={
        {499,0,0,0,0},{500,500,0,1,0},{749,500,0,1,0},{750,500,750,1,1},
        {1000,1000,750,0,1},{1500,1500,1500,1,0},{1501,1500,1500,1,0},
        {2400,2400,2400,0,1},{2401,2400,2400,0,1}};
    int failures=0;
    for(unsigned i=0;i<sizeof cases/sizeof cases[0];i++){
        struct sample s=cases[i];
        pulse_channel_step(&a,s.now);
        int ok=check(&a,a0,s.la,s.pa) && check(&b,b0,i?cases[i-1].lb:0,i?cases[i-1].pb:PULSE_FIRST);
        pulse_channel_step(&b,s.now);
        ok=ok && check(&a,a0,s.la,s.pa) && check(&b,b0,s.lb,s.pb);
        printf("%u %s\n",s.now,ok?"PASS":"FAIL");
        failures+=!ok;
    }
    struct pulse_channel c0={{4294967291u,10},{1300,1300},PULSE_FIRST},c=c0;
    pulse_channel_step(&c,4);
    failures+=!check(&c,c0,4294967291u,PULSE_FIRST);
    pulse_channel_step(&c,5);
    failures+=!check(&c,c0,5,PULSE_SECOND);
    pulse_channel_step(&c,38);
    failures+=!check(&c,c0,38,PULSE_FIRST);
    printf("failures=%d\n",failures);
    return failures!=0;
}
