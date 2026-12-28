#include <stdio.h>

int main(void)
{
    unsigned planned = 120u;
    unsigned started = 123u;
    unsigned sampled = 125u;
    unsigned delivered = 128u;
    unsigned now = 140u;

    printf("late=%u age=%u since_delivery=%u\n",
           started - planned, now - sampled, now - delivered);
    return 0;
}
