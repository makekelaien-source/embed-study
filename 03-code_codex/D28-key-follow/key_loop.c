#include "key_io.h"

void run_key_loop(void){
    while (1)
    {
        int a = gpio_input_level(GPIOA_IDR,0u);
        if (a == 1)
        {
            GPIOB_BSRR = 1u << 22  ;    
        }else{
            GPIOB_BSRR = 1u << 6;
        }
    }
}