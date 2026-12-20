#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    const uint32_t start = UINT32_MAX - 4u;
    const uint32_t checks[] = {UINT32_MAX, 0u, 3u, 6u};
    for (size_t i = 0; i < sizeof checks / sizeof checks[0]; ++i) {
        uint32_t elapsed = checks[i] - start;
        printf("%" PRIu32 " %" PRIu32 " %d\n", checks[i], elapsed, elapsed >= 10u);
    }
    return 0;
}
