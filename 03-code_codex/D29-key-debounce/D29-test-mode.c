#include <stdio.h>
#include "key_mode.h"
struct row { unsigned int t; int raw; enum control_mode expected; };
int main(void) {
    const struct row a[]={
        {0,1,MODE_MANUAL},{1,0,MODE_MANUAL},{11,0,MODE_MANUAL},
        {12,1,MODE_MANUAL},{15,0,MODE_MANUAL},{20,1,MODE_MANUAL},
        {29,1,MODE_MANUAL},{30,1,MODE_AUTO},{45,1,MODE_AUTO},
        {60,0,MODE_AUTO},{70,0,MODE_AUTO},{75,1,MODE_AUTO},
        {85,1,MODE_MANUAL},{100,1,MODE_MANUAL}};
    struct key_filter filter={1,1,0};
    int previous=1;
    enum control_mode mode=MODE_MANUAL;
    int bad=0;
    for(unsigned int i=0;i<14;++i){
        mode=key_mode_step(&filter,&previous,mode,a[i].t,a[i].raw);
        int ok=mode==a[i].expected && previous==filter.stable;
        printf("t=%u raw=%d stable=%d previous=%d mode=%d expected=%d %s\n",a[i].t,a[i].raw,filter.stable,previous,(int)mode,(int)a[i].expected,ok?"PASS":"FAIL");
        if(!ok)++bad;
    }
    printf("FAILED_ROWS=%d TOTAL_ROWS=14\n",bad);
    return bad?1:0;
}
