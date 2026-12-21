#include "D36-pair.h"

void check_pair(struct task *a, struct task *b, uint32_t now_ms){
    a->run = periodic_report(&a->timer.last_ms,now_ms,&a->skipped);
    b->run = periodic_report(&b->timer.last_ms,now_ms,&b->skipped);
}
