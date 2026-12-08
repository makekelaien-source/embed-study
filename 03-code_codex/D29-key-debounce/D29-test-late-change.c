#include <stdio.h>
#include "key_filter.h"
int main(void) {
    struct key_filter f={0,0,0};
    const unsigned int times[]={100,109,110};
    const int expected[]={0,0,1};
    int bad=0;
    for (unsigned int i=0;i<3;++i) {
        int got=key_stable_level(&f,times[i],1);
        printf("t=%u raw=1 got=%d expected=%d stable=%d candidate=%d since=%u\n",times[i],got,expected[i],f.stable,f.candidate,f.since_ms);
        if(got!=expected[i]) ++bad;
    }
    printf("FAILED_CHECKS=%d TOTAL_CHECKS=3\n",bad);
    return bad ? 1 : 0;
}
