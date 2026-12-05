#include "stdio.h"

unsigned int bsrr_command(unsigned int pin, unsigned int level){
    unsigned int position = 1u<<(pin);
    if (level == 1)
    {
        position = position | level;
    }else if (level = 0)
    {
        position = 1u << 16 + pin;
        position = position & level;
    }else{
    }
    return position;
}