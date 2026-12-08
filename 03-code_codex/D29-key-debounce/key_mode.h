#ifndef D29_KEY_MODE_H
#define D29_KEY_MODE_H
#include "key_filter.h"
enum control_mode { MODE_MANUAL = 0, MODE_AUTO = 1 };
int key_released(int *previous, int current);
enum control_mode key_mode_step(struct key_filter *filter, int *previous,
                                enum control_mode mode,
                                unsigned int now_ms, int raw);
#endif
