#include <stdint.h>

int gpio_input_level(uint32_t idr, unsigned int pin){
    if (pin > 15)
    {
        return -1;
    }
    int mask = 1u << pin ;
    int mask2 = idr & mask;
    if (mask == mask2)
    {
        return 1;
    }else return 0;
}