#include "machine.h"
#include <stdio.h>

int main(void)
{
    Sampler s = {IDLE, 0u};
    struct Row {
        uint32_t now;
        int request, ready;
        SampleState state;
        uint32_t since;
        Action action;
    } rows[] = {
        {99,0,0,IDLE,0,NONE},
        {100,1,0,WAITING,100,START},
        {103,1,0,WAITING,100,NONE},
        {105,0,1,IDLE,100,PUBLISH},
        {106,0,0,IDLE,100,NONE},
        {110,1,0,WAITING,110,START},
        {116,0,1,RECOVERING,116,NONE},
        {117,1,1,IDLE,116,DISCARD},
        {120,1,0,WAITING,120,START},
        {128,0,0,RECOVERING,128,NONE},
        {130,1,0,RECOVERING,128,NONE},
        {131,0,1,IDLE,128,DISCARD},
        {4294967293u,1,0,WAITING,4294967293u,START},
        {2,0,0,WAITING,4294967293u,NONE},
        {3,0,0,RECOVERING,3,NONE},
        {7,0,1,FAULT,3,NONE},
        {8,1,1,FAULT,3,NONE}
    };
    int errors = 0;
    for (unsigned i = 0; i < sizeof rows / sizeof rows[0]; ++i) {
        struct Row r = rows[i];
        Action got = sample_step(&s, r.now, r.request, r.ready);
        if (got != r.action || s.state != r.state || s.since_ms != r.since) {
            printf("row %u: action=%d state=%d since=%u\n", i+1u,
                   (int)got, (int)s.state, (unsigned)s.since_ms);
            ++errors;
        }
    }
    printf("errors=%d\n", errors);
    return errors;
}
