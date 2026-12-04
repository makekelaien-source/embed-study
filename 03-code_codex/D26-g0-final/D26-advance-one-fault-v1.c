/* Teacher-provided diagnostic version. Student identifies and repairs the defect. */
#include "D26-advance-one.h"

enum QueueResult advance_one(struct IntQueue *q, enum DeviceState *state)
{
    int event = START;
    enum QueueResult result = queue_pop(q, &event);
    if (result != QUEUE_FULL) {
        *state = device_step(*state, event);
    }
    return result;
}
