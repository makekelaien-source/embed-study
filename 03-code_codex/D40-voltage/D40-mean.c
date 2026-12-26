#include <stdint.h>

uint16_t mean_mv(uint32_t sum){
    return (uint16_t) (((sum*3300)+(10*4095)) / (4095*20));
}