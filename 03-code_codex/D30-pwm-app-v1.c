#include "D30-pwm-app.h"

void puwm_app_step(
struct periodic_job jobs[2],
uint32_t pulses_us[2],uint32_t now_ms){
    int a = periodic_take(jobs[0].last_ms,now_ms);
    int b = periodic_take(jobs[1].last_ms,now_ms);
    if (a == 1 & now_ms % 1000 !=0)
    {
        pulses_us[0] = 1500;
    }else if (a == 1 & now_ms % 1000 ==0)
    {
        pulses_us[0] = 1000;
    }

    if (b == 1 & now_ms % 1500 !=0)
    {
        pulses_us[0] = 1250;
    }else if (b == 1 & now_ms % 1500 ==0)
    {
        pulses_us[0] = 1750;
    }
    }