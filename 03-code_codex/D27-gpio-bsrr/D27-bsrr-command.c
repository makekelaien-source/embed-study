#include "stdio.h"

unsigned int bsrr_command(unsigned int pin, unsigned int level){
    unsigned int position = 1u<<(pin);
    if (level == 1)
    {
    }else if (level == 0)
    {
        position = 1u<<(pin+16);
    }
    return position;
}