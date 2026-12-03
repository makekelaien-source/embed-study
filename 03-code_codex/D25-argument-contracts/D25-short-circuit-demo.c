#include <stddef.h>
#include <stdio.h>
int main(void)
{
    int value = 42;
    const int *p = NULL;
    int has_positive_first = p != NULL && p[0] > 0;
    printf("NULL case: has_positive_first=%d\n", has_positive_first);
    p = &value;
    has_positive_first = p != NULL && p[0] > 0;
    printf("valid int case: has_positive_first=%d\n", has_positive_first);
    return !(has_positive_first == 1);
}
