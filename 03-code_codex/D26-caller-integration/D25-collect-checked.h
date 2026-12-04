#ifndef D25_COLLECT_CHECKED_H
#define D25_COLLECT_CHECKED_H
#include "../D22-statistics/sample-stats.h"
#include "../D21-queue-device/D20-device-state.h"
enum CollectResult { COLLECT_OK, COLLECT_NO_DATA, COLLECT_INACTIVE, COLLECT_BAD_ARGUMENT };
enum CollectResult collect_samples(enum DeviceState state,
                                  const int samples[], int count,
                                  struct SampleStats *out);
#endif
