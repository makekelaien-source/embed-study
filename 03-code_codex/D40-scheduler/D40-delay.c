#include "D40-delay.h"

void report_delay(struct task *a, struct task *b,
                uint32_t now_ms,uint32_t a_cost_ms,
                uint32_t *late_a, uint32_t *late_b){
    check_pair(a,b,now_ms);
    if (a->run == 1 && b->run == 1)
    {
        *late_a = (now_ms - a->timer.last_ms);
        *late_b = (now_ms - b->timer.last_ms + a_cost_ms);
    }else if (a->run == 1 &&b->run == 0)
    {
        *late_a = (now_ms - a->timer.last_ms);
        *late_b = 0 ;
    }else if (a->run == 0 && b->run == 1)
    {
        *late_a = 0 ;
        *late_b = (now_ms - b->timer.last_ms);
    }else {
        *late_a = 0 ;
        *late_b = 0 ;
    }
}