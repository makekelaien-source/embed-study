/* Teacher arithmetic demonstration, not the student scheduler answer. */
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    const uint32_t start[] = {100u, 100u, UINT32_MAX - 4u};
    const uint32_t now[] = {109u, 110u, 6u};
    const uint32_t expected[] = {9u, 10u, 11u};
    int failed = 0;
    for (unsigned int i = 0u; i < 3u; ++i) {
        uint32_t elapsed = now[i] - start[i];
        printf("case%u elapsed=%" PRIu32 "\n", i + 1u, elapsed);
        if (elapsed != expected[i]) {
            failed = 1;
        }
    }
    return failed;
}
