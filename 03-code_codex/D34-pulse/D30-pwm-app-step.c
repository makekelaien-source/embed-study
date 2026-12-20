#include "D30-pwm-app.h"

void pwm_app_step(
struct periodic_job jobs[2],
uint32_t pulses_us[2],uint32_t now_ms){
    int a = periodic_take(&jobs[0],now_ms);
    int b = periodic_take(&jobs[1],now_ms);
    if (a == 1)
    {
        if (pulses_us [0] == 1000)
        {
            pulses_us[0] = 1500;
        }
        else if (pulses_us [0] == 1500)
        {
            pulses_us[0] = 1000;
        }
    }
    if (b == 1)
    {
        if (pulses_us [1]== 1750)
        {
            pulses_us[1] = 1250;
        }
        else if (pulses_us [1]== 1250)
        {
            pulses_us[1] = 1750;
        }
    }
}