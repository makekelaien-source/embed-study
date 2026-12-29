#include "sampler.h"

int start_if_due(struct sampler *s, uint32_t now_ms){
    int a = periodic_report(&s->timer, now_ms, &s->skipped);
    if (a == 0)
    {   return 0;
    }else{
        s->round ++;
        s->started_ms = now_ms;
        return 1 ;     
}
}

/*periodic_report:
计算now和之前有没有过一周期，过了的话 算跳过和现在时间返回1 没过返回0
*/

/*该函数：
结算是否判定，记录判定轮次、判定时间*/