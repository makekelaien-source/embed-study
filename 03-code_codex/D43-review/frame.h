#ifndef D42_FRAME_H
#define D42_FRAME_H

typedef struct {
    unsigned round;
    unsigned value;
} Sample;

typedef struct {
    unsigned accepted;
    unsigned faults;
    unsigned a;
    unsigned b;
} Report;

void finish_round(unsigned current, unsigned elapsed,
                  Sample a, Sample b, Report *out);

#endif
