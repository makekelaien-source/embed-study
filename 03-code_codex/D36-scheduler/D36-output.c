#include <stdio.h>

int pack_ten(int count, int *surplus)
{
    if (count < 10) {
        *surplus = 0;
        return 0;
    }
    *surplus = count - 10;
    return 1;
}

int main(void)
{
    int extra = 99;
    int ok = pack_ten(14, &extra);
    printf("%d %d\n", ok, extra);
    return 0;
}
