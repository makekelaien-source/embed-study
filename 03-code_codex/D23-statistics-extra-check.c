#include "D22-statistics/collect-samples.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

/* Teacher supplemental caller only; collect_samples is supplied separately. */
static void assert_report(const struct SampleStats *report,
                          int valid_count, int invalid_count,
                          int sum, float average)
{
    assert(report->valid_count == valid_count);
    assert(report->invalid_count == invalid_count);
    assert(report->sum == sum);
    assert(report->average == average);
}

static void assert_input_unchanged(const int actual[], const int saved[],
                                   int count)
{
    for (int i = 0; i < count; i++) {
        assert(actual[i] == saved[i]);
    }
}

int main(void)
{
    int zero[] = {0};
    const int saved_zero[] = {0};
    int cancellation[] = {12, -999, -12};
    const int saved_cancellation[] = {12, -999, -12};
    int negative[] = {-12, -999, -6};
    const int saved_negative[] = {-12, -999, -6};
    int active_batch[] = {20, -999, 10};
    const int saved_active_batch[] = {20, -999, 10};
    int inactive_batch[] = {100, -999, 200};
    const int saved_inactive_batch[] = {100, -999, 200};
    int invalid[] = {-999, -999, -999};
    const int saved_invalid[] = {-999, -999, -999};
    const enum DeviceState inactive_states[] = {BOOT, IDLE, SAFE};
    struct SampleStats report = {7, 8, 9, 10.0f};
    enum CollectResult result;

    /* A measured zero is valid data, rather than an empty-result placeholder. */
    result = collect_samples(RUN, zero, 1, &report);
    assert(result == COLLECT_OK);
    assert_report(&report, 1, 0, 0, 0.0f);
    assert_input_unchanged(zero, saved_zero, 1);

    /* Two valid samples can also cancel to a genuine zero average. */
    result = collect_samples(RUN, cancellation, 3, &report);
    assert(result == COLLECT_OK);
    assert_report(&report, 2, 1, 0, 0.0f);
    assert_input_unchanged(cancellation, saved_cancellation, 3);

    /* Negative values other than the fault sentinel remain valid samples. */
    result = collect_samples(RUN, negative, 3, &report);
    assert(result == COLLECT_OK);
    assert_report(&report, 2, 1, -18, -9.0f);
    assert_input_unchanged(negative, saved_negative, 3);

    /* Across calls: generate a report, preserve it, then replace it with no data. */
    result = collect_samples(RUN, active_batch, 3, &report);
    assert(result == COLLECT_OK);
    assert_report(&report, 2, 1, 30, 15.0f);
    assert_input_unchanged(active_batch, saved_active_batch, 3);

    for (int i = 0; i < 3; i++) {
        result = collect_samples(inactive_states[i], inactive_batch, 3, &report);
        assert(result == COLLECT_INACTIVE);
        assert_report(&report, 2, 1, 30, 15.0f);
        assert_input_unchanged(inactive_batch, saved_inactive_batch, 3);
    }

    /* Inactive status takes precedence even when the requested batch is empty. */
    for (int i = 0; i < 3; i++) {
        result = collect_samples(inactive_states[i], NULL, 0, &report);
        assert(result == COLLECT_INACTIVE);
        assert_report(&report, 2, 1, 30, 15.0f);
    }

    result = collect_samples(RUN, invalid, 3, &report);
    assert(result == COLLECT_NO_DATA);
    assert_report(&report, 0, 3, 0, 0.0f);
    assert_input_unchanged(invalid, saved_invalid, 3);

    puts("D23_STATISTICS_EXTRA_CHECKS=PASS");
    return 0;
}
