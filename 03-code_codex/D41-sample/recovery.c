#include "machine.h"

Recovery decide_recovery(uint32_t since_ms, uint32_t now_ms, int ready)
{
    if (now_ms - since_ms >= 4u) return EXPIRED;
    if (ready == 1) return DRAIN;
    return PENDING;
}
