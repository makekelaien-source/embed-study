#include <stddef.h>
#include <stdio.h>
int main(void)
{
    int value = 42;
    const int *p = NULL;
    int has_positive_first = p != NULL && p[0] > 0;
    printf("%d\n", has_positive_first);
    p = &value;
    has_positive_first = p != NULL && p[0] > 0;
    printf("%d\n", has_positive_first);
    return 0;
}
