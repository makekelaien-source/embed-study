#include "D34-update-all.h"

void update_all(struct pulse_channel *channels,
                size_t count,
                uint32_t now_ms)
{
    if (count == 0)
    {
        /* code */
    }
    else{for (int i = 0; i < count; i++)
    {
        pulse_channel_step(&channels[i],now_ms);
    }
}
    
}