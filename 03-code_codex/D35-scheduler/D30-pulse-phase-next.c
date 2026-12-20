/* Teacher reference explicitly requested by the student; C11 enum arithmetic. */
#include "D30-pulse-channel.h"

enum pulse_phase pulse_phase_next(enum pulse_phase phase)
{
    return 1 - phase;
}
