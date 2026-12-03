#include "sample-stats.h"
#include <stdio.h>
int main(void) {
    const int data[][1]={{123},{42},{-999}};
    const int counts[]={0,1,1};
    const struct SampleStats expected[]={{0,0,0,0},{1,0,42,42},{0,1,0,0}};
    for (int i=0;i<3;++i) {
        struct SampleStats got=summarize_samples(data[i],counts[i]);
        printf("case%d valid=%d invalid=%d sum=%d average=%.1f\n",i,got.valid_count,got.invalid_count,got.sum,(double)got.average);
        if(got.valid_count!=expected[i].valid_count || got.invalid_count!=expected[i].invalid_count || got.sum!=expected[i].sum || got.average!=expected[i].average) return 1;
    }
    return 0;
}
