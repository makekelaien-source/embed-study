#include <stdint.h>
#define WAIT 0
#define READ 1
#define TIMEOUT 2

int decide_sample(uint32_t start_ms, uint32_t now_ms, int ready);
