#ifndef D26_ADVANCE_ONE_H
#define D26_ADVANCE_ONE_H
#include "../D21-queue-device/D19-ring-queue.h"
#include "../D21-queue-device/D20-device-state.h"
enum QueueResult advance_one(struct IntQueue *q, enum DeviceState *state);
#endif
