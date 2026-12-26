#include <stdint.h>
#include <stdio.h>

uint16_t mean_mv(uint32_t sum);

int main(void)
{
    unsigned errors = 0;
    for (uint32_t sum = 0; sum <= 81900u; ++sum) {
        double ideal = (double)sum / 20.0 * 3300.0 / 4095.0;
        uint16_t expected = (uint16_t)(ideal + 0.5);
        uint16_t got = mean_mv(sum);
        if (got != expected) {
            if (errors < 10u)
                printf("sum=%u expected=%u got=%u\n", (unsigned)sum,
                       (unsigned)expected, (unsigned)got);
            ++errors;
        }
    }
    printf("checked=81901 errors=%u\n", errors);
    return errors != 0u;
}
