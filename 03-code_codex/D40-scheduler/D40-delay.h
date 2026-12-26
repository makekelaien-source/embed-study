#include "D36-pair.h"
void report_delay(struct task *a, struct task *b,
                  uint32_t now_ms, uint32_t a_cost_ms,
                  uint32_t *late_a, uint32_t *late_b);
