#include <stdio.h>

int main(void)
{
    unsigned round_a[] = {7u, 8u, 9u};
    unsigned round_b[] = {7u, 7u, 9u};
    unsigned a[] = {210u, 211u, 4092u};
    unsigned b[] = {1454u, 1454u, 0u};
    unsigned accepted = 0u;
    for (unsigned i = 0; i < 3u; ++i) {
        if (round_a[i] != round_b[i]) {
            puts("incomplete");
            continue;
        }
        ++accepted;
        printf("%u %u %u\n", round_a[i], a[i], b[i]);
    }
    printf("accepted=%u\n", accepted);
    return 0;
}
