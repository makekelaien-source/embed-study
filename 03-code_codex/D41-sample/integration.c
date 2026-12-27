#include "machine.h"
#include "../D41-angle/angle.h"
#include <stdio.h>

int main(void)
{
    Sampler s = {IDLE, 0u};
    int ready = 0, services = 0, published = 0, discarded = 0;
    int target = 90;
    uint32_t raw = 0;
    for (uint32_t now = 100; now <= 113; ++now) {
        if (now == 106) { ready = 1; raw = 4080; }
        if (now == 112) { ready = 1; raw = 10; }
        Action a = sample_step(&s, now, now == 100 || now == 108, ready);
        if (a == PUBLISH) {
            target = knob_angle(raw, 10, 4080);
            ++published;
        }
        if (a == DISCARD) ++discarded;
        printf("%u %d %d %d\n", (unsigned)now, ready, (int)a, target);
        if (a == DISCARD || a == PUBLISH) ready = 0;
        ++services;
        if (target != (now < 112 ? 90 : 0)) return 1;
    }
    printf("services=%d published=%d discarded=%d\n", services, published, discarded);
    return services != 14 || published != 1 || discarded != 1;
}
