#include "key_mode.h"

int key_released(int *previous, int current){
    if (*previous == 0 && current == 1)
    {
        *previous = current;
        return 1;
    }else{
        *previous = current;
        return 0;
    }
}
