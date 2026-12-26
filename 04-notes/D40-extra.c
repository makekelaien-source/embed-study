#include "D40-delay.h"
#include <stdio.h>

static int test(struct task *a, struct task *b, uint32_t now, uint32_t cost,
                int ra, int rb, uint32_t la, uint32_t lb,
                uint32_t sa, uint32_t sb, uint32_t ta, uint32_t tb)
{
    uint32_t x=99, y=99;
    report_delay(a,b,now,cost,&x,&y);
    int bad = a->run!=ra || b->run!=rb || x!=la || y!=lb ||
              a->skipped!=sa || b->skipped!=sb ||
              a->timer.last_ms!=ta || b->timer.last_ms!=tb ||
              a->timer.period_ms!=10 || b->timer.period_ms!=20;
    printf("%u run %d %d delay %u %u %s\n",now,a->run,b->run,x,y,bad?"FAIL":"PASS");
    printf("state %u %u %u %u\n",a->timer.last_ms,b->timer.last_ms,a->skipped,b->skipped);
    return bad;
}
int main(void)
{
    struct task a={{100,10},0,0},b={{100,20},0,0};
    int n=test(&a,&b,109,4,0,0,0,0,0,0,100,100);
    n+=test(&a,&b,118,4,1,0,8,0,0,0,110,100);
    n+=test(&a,&b,120,4,1,1,0,4,0,0,120,120);
    n+=test(&a,&b,120,4,0,0,0,0,0,0,120,120);
    n+=test(&a,&b,165,4,1,1,5,9,3,1,160,160);
    a.timer.last_ms=160; b.timer.last_ms=145;
    n+=test(&a,&b,167,4,0,1,0,2,0,0,160,165);
    a.timer.last_ms=4294967284u; b.timer.last_ms=4294967274u;
    n+=test(&a,&b,1,4,1,1,3,7,0,0,4294967294u,4294967294u);
    a.timer.last_ms=110; b.timer.last_ms=103;
    n+=test(&a,&b,125,4,1,1,5,6,0,0,120,123);
    return n;
}
