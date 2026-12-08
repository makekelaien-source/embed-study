#include "exti_demo.h"

void EXTI0_IRQHANDAler(void){
    int count = 0;
    if (simulated_pr == 0)
    {
    }else{
        simulated_pr = exti0_acknowledge;
        count ++;
    }
    if (simulated_pr = 8)
    {
        exti0_pending;
    }
    
    
}