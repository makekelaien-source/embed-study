#include <stdio.h>

int main(void)
{
    enum { NONE, START, PUBLISH, DISCARD };
    int time[] =   {105, 106, 107, 108, 112};
    int ready[] =  {0, 1, 1, 0, 1};
    int action[] = {NONE, NONE, DISCARD, START, PUBLISH};
    int angle[] =  {90, 180, 180, 180, 0};
    int target = 90;

    for (int i = 0; i < 5; ++i) {
        if (ready[i] == 1)
            target = angle[i];
        printf("%d %d %d\n", time[i], action[i], target);
    }
    return 0;
}
