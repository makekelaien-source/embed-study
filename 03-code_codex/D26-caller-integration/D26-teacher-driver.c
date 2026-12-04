/* Teacher harness. No implementation of the student's caller. */
#include "D26-caller.h"
#include "stats-equal.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    const int mixed[] = {42, -999, 18};
    const int invalid[] = {-999, -999};
    const int zero[] = {0};
    const struct SampleStats old = {2, 1, 30, 15.0f};
    const struct {
        enum DeviceState state;
        const int *samples;
        int count;
        int has_report;
        enum CollectResult expected_status;
        struct SampleStats expected_report;
    } cases[] = {
        {RUN, mixed, 3, 1, COLLECT_OK, {2, 1, 60, 30.0f}},
        {RUN, NULL, 0, 1, COLLECT_NO_DATA, {0, 0, 0, 0}},
        {RUN, invalid, 2, 1, COLLECT_NO_DATA, {0, 2, 0, 0}},
        {IDLE, mixed, 3, 1, COLLECT_INACTIVE, {2, 1, 30, 15.0f}},
        {IDLE, NULL, 0, 1, COLLECT_INACTIVE, {2, 1, 30, 15.0f}},
        {RUN, NULL, 2, 1, COLLECT_BAD_ARGUMENT, {2, 1, 30, 15.0f}},
        {IDLE, NULL, 2, 1, COLLECT_BAD_ARGUMENT, {2, 1, 30, 15.0f}},
        {RUN, mixed, -1, 1, COLLECT_BAD_ARGUMENT, {2, 1, 30, 15.0f}},
        {RUN, mixed, 3, 0, COLLECT_BAD_ARGUMENT, {2, 1, 30, 15.0f}},
        {RUN, zero, 1, 1, COLLECT_OK, {1, 0, 0, 0}},
        {BOOT, mixed, 3, 1, COLLECT_INACTIVE, {2, 1, 30, 15.0f}},
        {SAFE, mixed, 3, 1, COLLECT_INACTIVE, {2, 1, 30, 15.0f}}
    };
    if (argc != 2) return 2;
    int i = atoi(argv[1]);
    if (i < 0 || i >= (int)(sizeof cases / sizeof cases[0])) return 2;
    struct SampleStats report = old;
    struct SampleStats *out = NULL;
    if (cases[i].has_report) out = &report;
    enum CollectResult got = collect_and_print(cases[i].state, cases[i].samples,
                                               cases[i].count, out);
    if (got != cases[i].expected_status ||
        !sample_stats_equal(report, cases[i].expected_report) ||
        mixed[0] != 42 || mixed[1] != -999 || mixed[2] != 18 ||
        invalid[0] != -999 || invalid[1] != -999 || zero[0] != 0) {
        fprintf(stderr, "FAIL case=%d status=%d report=(%d,%d,%d,%.1f)\n",
                i, got, report.valid_count, report.invalid_count,
                report.sum, (double)report.average);
        return 1;
    }
    /* In the same process, return to a valid batch after every tested path. */
    struct SampleStats next = old;
    got = collect_and_print(RUN, mixed, 3, &next);
    struct SampleStats expected_next = {2, 1, 60, 30.0f};
    if (got != COLLECT_OK || !sample_stats_equal(next, expected_next)) return 3;
    return 0;
}
