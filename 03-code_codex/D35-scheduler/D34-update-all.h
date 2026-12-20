#pragma once
#include <stddef.h>
#include "D30-pulse-channel.h"

void pulse_channel_step(struct pulse_channel *channel, uint32_t now_ms);
void update_all(struct pulse_channel *channels, size_t count, uint32_t now_ms);
