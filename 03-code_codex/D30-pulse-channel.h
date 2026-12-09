#ifndef D30_PULSE_CHANNEL_H
#define D30_PULSE_CHANNEL_H

#include "D30-periodic-types.h"

enum pulse_phase {
    PULSE_FIRST = 0,
    PULSE_SECOND = 1
};

struct pulse_channel {
    struct periodic_job timer;
    uint32_t width_us[2];
    enum pulse_phase phase;
};

/* Caller supplies a valid object with phase FIRST or SECOND. Units: microseconds. */
uint32_t pulse_channel_width(const struct pulse_channel *channel);

/* Valid input: PULSE_FIRST or PULSE_SECOND. Returns the other phase. */
enum pulse_phase pulse_phase_next(enum pulse_phase phase);

#endif
