#include <stdio.h>
#include "key_filter.h"
struct sample { unsigned int t; int raw; int expected; };
static int run_case(const char *name, int initial, const struct sample *a, unsigned int n) {
    struct key_filter f = {initial, initial, 0};
    int failures = 0;
    for (unsigned int i=0; i<n; ++i) {
        int got=key_stable_level(&f,a[i].t,a[i].raw);
        printf("%s t=%u raw=%d got=%d expected=%d stable=%d candidate=%d since=%u\n",name,a[i].t,a[i].raw,got,a[i].expected,f.stable,f.candidate,f.since_ms);
        if(got!=a[i].expected) ++failures;
    }
    return failures;
}
int main(void) {
    const struct sample a[]={{3,1,0},{8,1,0},{13,1,1},{20,1,1}};
    const struct sample b[]={{3,1,0},{8,1,0},{16,1,1}};
    const struct sample c[]={{2,1,0},{5,0,0},{7,1,0},{15,1,0},{19,1,1}};
    const struct sample d[]={{4,0,1},{13,0,1},{14,0,0}};
    int bad=0;
    bad+=run_case("exact",0,a,4);
    bad+=run_case("late",0,b,3);
    bad+=run_case("bounce",0,c,5);
    bad+=run_case("press",1,d,3);
    printf("FAILED_CHECKS=%d TOTAL_CHECKS=15\n",bad);
    return bad ? 1 : 0;
}
