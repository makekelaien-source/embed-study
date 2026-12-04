#include "stats-equal.h"

int sample_stats_equal(struct SampleStats left, struct SampleStats right)
{
    return left.valid_count == right.valid_count &&
           left.invalid_count == right.invalid_count &&
           left.sum == right.sum &&
           left.average == right.average;
}
