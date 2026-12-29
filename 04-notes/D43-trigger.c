#include <stdio.h>

int main(void)
{
    int angles[] = {30, 29, 31, 85, 85, 30};
    int recording = 0;
    for (int i = 0; i < 6; ++i) {
        int angle = angles[i];
        int abnormal = angle < 29 || angle > 31;
        if (abnormal && !recording) {
            recording = 1;
            printf("trigger %d %d\n", i, angle);
        }
    }
    return 0;
}
