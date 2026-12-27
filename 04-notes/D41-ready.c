#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t start = 100u;
    uint32_t checks[] = {101u, 104u, 107u};
    uint32_t ready_at[] = {103u, 109u, 107u};
    for (unsigned i = 0; i < 3u; ++i) {
        for (unsigned j = 0; j < 3u; ++j) {
            uint32_t now = checks[j];
            uint32_t age = now - start;
            printf("%u ", (unsigned)now);
            if (age >= 6u) {
                puts("timeout");
                break;
            }
            if (now >= ready_at[i]) {
                puts("read");
                break;
            }
            puts("wait");
        }
    }
    return 0;
}
