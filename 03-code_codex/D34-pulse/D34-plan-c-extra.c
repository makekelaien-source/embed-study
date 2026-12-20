#include "D30-periodic-types.h"
#include <stdio.h>
#include <inttypes.h>
#include <limits.h>
int plan_C(struct periodic_job *, uint32_t);
int main(void){
    printf("INT_MAX=%d\n",INT_MAX);
    uint32_t tests[][4]={{95,10,135,135},{107,10,135,127},{UINT32_MAX-5,10,7,4},{0,10,3000000000u,3000000000u},{0,1,UINT32_MAX,UINT32_MAX}};
    int failed=0;
    for(unsigned i=0;i<5;i++){
        struct periodic_job job={tests[i][0],tests[i][1]};
        int r=plan_C(&job,tests[i][2]);
        int ok=r==1 && job.last_ms==tests[i][3] && job.period_ms==tests[i][1];
        printf("last=%"PRIu32" period=%"PRIu32" now=%"PRIu32" got=%d/%"PRIu32" %s\n",tests[i][0],tests[i][1],tests[i][2],r,job.last_ms,ok?"PASS":"FAIL");
        failed+=!ok;
    }
    return failed!=0;
}
