#include <stdint.h>

uint32_t gpio_set_mode(uint32_t old_moder, unsigned int pin, unsigned int mode){
    if (mode>3 || pin>15)
    {
        return old_moder;}
    unsigned int low_bit = pin*2u;
    uint32_t placed = mode << low_bit; /*修改000000*/
    uint32_t mask = 3u << low_bit;/*1100 0000*/
    uint32_t mask2 = 0u;
    mask2 = old_moder & ~mask;
    old_moder = placed | mask2;
    return old_moder;
    /*输入模式，要将对应pin的二进制改为00
    pin 为三 所以是 6 7
    而0xFF代表1111 1111 我要改成 0011 1111*/
}
