#include "D30-pulse-channel.h"

void pulse_channel_step(struct pulse_channel *channel,
                        uint32_t now_ms)
{
    uint32_t judge = periodic_take(channel->timer.last_ms,now_ms);
    if (judge == 1)
    {
        channel->phase = pulse_phase_next(channel->phase);
    }
}
