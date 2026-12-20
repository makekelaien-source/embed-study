#ifndef D30_PWM_APP_H
#define D30_PWM_APP_H

#include "D30-periodic-types.h"

/* Both arrays have exactly two initialized elements; no invalid-argument cases. */
void pwm_app_step(struct periodic_job jobs[2], uint32_t pulses_us[2], uint32_t now_ms);

#endif
