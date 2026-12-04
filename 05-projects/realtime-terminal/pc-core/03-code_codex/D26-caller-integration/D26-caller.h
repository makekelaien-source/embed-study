#ifndef D26_CALLER_H
#define D26_CALLER_H
#include "D25-collect-checked.h"

enum CollectResult collect_and_print(enum DeviceState state,
                                    const int samples[], int count,
                                    struct SampleStats *report);
#endif
