#include "key_mode.h"

enum control_mode key_mode_step(
    struct key_filter *filter,int *previous,
    enum control_mode mode,unsigned int now_ms,
    int raw
){
    if (key_released(previous, key_stable_level(filter, now_ms, raw) == 1))
    {
        if (mode + 1 == 1)
        {
            mode = 1;
        }
        else{mode = 0;}
    }
    return mode;
}/*模式切换只由“松开事件”触发 手动0 自动1*/