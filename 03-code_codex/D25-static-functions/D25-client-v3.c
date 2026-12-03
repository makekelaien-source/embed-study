#include "D25-adjust.h"
#include <stdio.h>
int add_one(int value);
int main(void)
{
    int result = adjust_value(7);
    printf("result=%d\n", result);
    return result != 8;
}
