#include "frame.h"
#include <stdio.h>

int main(void)
{
    const struct {
        unsigned current, elapsed;
        Sample a, b;
        Report expected;
    } cases[] = {
        {7, 4, {7,210}, {7,1454}, {1,0,210,1454}},
        {8, 6, {8,211}, {7,1454}, {1,1,210,1454}},
        {9, 5, {9,4092}, {9,0}, {2,1,4092,0}},
        {10, 6, {10,300}, {10,400}, {2,2,4092,0}},
        {11, 4, {10,300}, {11,400}, {2,3,4092,0}},
        {12, 4, {10,300}, {10,400}, {2,4,4092,0}},
        {13, 4, {13,4092}, {13,0}, {3,4,4092,0}},
        {14, 7, {14,1}, {14,2}, {3,5,4092,0}},
        {15, 3, {15,0}, {15,0}, {4,5,0,0}}
    };
    Report out = {0};
    for (unsigned i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        finish_round(cases[i].current, cases[i].elapsed,
                     cases[i].a, cases[i].b, &out);
        printf("%u %u %u %u %u\n", cases[i].current, out.accepted,
               out.faults, out.a, out.b);
        Report e = cases[i].expected;
        if (out.accepted != e.accepted || out.faults != e.faults ||
            out.a != e.a || out.b != e.b) {
            return 1;
        }
    }
    return 0;
}
