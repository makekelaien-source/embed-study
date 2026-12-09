/* Teacher reference, provided after the student explicitly requested the implementation. */
#include "D30-pulse-channel.h"

uint32_t pulse_channel_width(const struct pulse_channel *channel)
{
    return channel->width_us[channel->phase];
}
