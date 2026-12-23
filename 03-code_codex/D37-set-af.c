#include <stdint.h>

uint32_t afr[2] = {0x72000000u, 0xFFFFFFFFu};
void set_af(uint32_t afr[], unsigned pin, unsigned af){
    if ((pin/8) == 0)
    {
        afr[0] &= ~(15u<< 4 * (pin % 8));
        afr[0] |= af<< 4 * (pin % 8);
    }else{
        afr[1] &= ~(15u<< 4 * (pin % 8));
        afr[1] |= af<< 4 * (pin % 8);
    }   
}