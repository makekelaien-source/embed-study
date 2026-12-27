#include <stdint.h>

int knob_angle(uint32_t raw, uint32_t low, uint32_t high){
    if (low >= high)
    {
        return -1;
    }else if (raw > high)
    {
        return 180;
    }else if (raw < low)
    {
        return 0;
    }
    else{
        return (int)((((raw-low)*180)+((high-low)/2))/(high-low));
    }
}