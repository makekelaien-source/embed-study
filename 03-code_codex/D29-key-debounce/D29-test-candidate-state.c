#include <stdio.h>
#include "key_filter.h"
struct row { unsigned int t; int raw; int stable; unsigned int since; };
int main(void) {
    const struct row a[]={{0,0,0,0},{100,1,0,100},{109,1,0,100},{110,0,0,110},{115,1,0,115},{124,1,0,115},{125,1,1,115},{130,0,1,130},{140,0,0,130}};
    struct key_filter f={0,0,0};
    int bad=0;
    for (unsigned int i=0;i<9;++i) {
        int got=key_stable_level(&f,a[i].t,a[i].raw);
        int ok=got==a[i].stable && f.stable==a[i].stable && f.candidate==a[i].raw && f.since_ms==a[i].since;
        printf("t=%u got=%d stable=%d candidate=%d since=%u %s\n",a[i].t,got,f.stable,f.candidate,f.since_ms,ok?"PASS":"FAIL");
        if(!ok)++bad;
    }
    printf("FAILED_STATE_ROWS=%d TOTAL_STATE_ROWS=9\n",bad);
    return bad ? 1 : 0;
}
