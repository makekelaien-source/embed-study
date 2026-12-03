#include "D25-adjust.h"
#include <stdio.h>
int add_one(int value);
int main(void)
{
    int result = add_one(7);
    printf("result=%d\n", result);
    return result != 8;
}
