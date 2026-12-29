#include <stdio.h>

int main(void)
{
    const int low = 35, high = 125;
    const int input[] = {35, 55, 125};
    for (unsigned i = 0; i < 3; ++i) {
        int mirrored = low + (high - input[i]);
        printf("%d -> %d\n", input[i], mirrored);
    }
    return 0;
}
