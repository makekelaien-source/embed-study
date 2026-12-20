#include "D30-periodic-types.h"
#include <stdio.h>
#include <inttypes.h>
int plan_C(struct periodic_job *job, uint32_t now_ms);
int main(void){
    struct periodic_job jobs[]={{100,10},{103,10},{100,10},{100,10}};
    const unsigned cases[][4]={{0,135,1,130},{0,136,0,130},{0,140,1,140},{1,135,1,133},{2,109,0,100},{2,110,1,110},{3,130,1,130}};
    int failures=0;
    for(unsigned i=0;i<sizeof cases/sizeof cases[0];++i){
        struct periodic_job *j=&jobs[cases[i][0]];
        uint32_t before=j->last_ms;
        int got=plan_C(j,cases[i][1]);
        int ok=got==(int)cases[i][2] && j->last_ms==cases[i][3] && j->period_ms==10;
        printf("job=%u before=%" PRIu32 " now=%u actual=%d/%" PRIu32 " expected=%u/%u %s\n",cases[i][0],before,cases[i][1],got,j->last_ms,cases[i][2],cases[i][3],ok?"PASS":"FAIL");
        failures+=!ok;
    }
    return failures?1:0;
}
