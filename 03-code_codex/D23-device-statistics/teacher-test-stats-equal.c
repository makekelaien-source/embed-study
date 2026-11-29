#include "stats-equal.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
    struct SampleStats a = {2, 1, 50, 25.0f};
    struct SampleStats b = a;
    assert(sample_stats_equal(a, b) == 1);
    b.valid_count = 3;
    assert(sample_stats_equal(a, b) == 0);
    b = a;
    b.invalid_count = 2;
    assert(sample_stats_equal(a, b) == 0);
    b = a;
    b.sum = 51;
    assert(sample_stats_equal(a, b) == 0);
    b = a;
    b.average = 26.0f;
    assert(sample_stats_equal(a, b) == 0);
    struct SampleStats empty = {0};
    struct SampleStats zero = {1, 0, 0, 0.0f};
    assert(sample_stats_equal(empty, empty) == 1);
    assert(sample_stats_equal(empty, zero) == 0);
    assert(sample_stats_equal(zero, empty) == 0);
    puts("D23_STATS_EQUAL_CHECKS=PASS");
    return 0;
}
