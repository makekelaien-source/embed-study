#include <stdio.h>

int key_released(int *previous, int current);

int main(void)
{
    const int samples[] = {0, 1, 0, 1, 1};
    int previous = 0;
    int events = 0;
    for (size_t i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        events += key_released(&previous, samples[i]);
    }
    printf("RAW_RELEASES=%d\n", events);
    return events == 2 ? 0 : 1;
}
