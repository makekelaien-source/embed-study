#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "submit-command.h"
#include "queue-device-all.h"
#include "collect-samples.h"
#include "stats-equal.h"

#ifdef NDEBUG
#error "Teacher boundary validation requires enabled assertions."
#endif

/* Teacher host validation only. No student implementation is replaced.
   Preconditions: initialized valid queue; valid state/report objects;
   positive sample count has a readable array; NULL is used only with count 0.
   Every operation under test is executed outside assert. Expected reports and
   queue fields are independent constants, never aliases of the actual object. */

static void expect_queue(const struct IntQueue *q, const int slots[],
                         unsigned int head, unsigned int tail,
                         unsigned int count)
{
    assert(q->head == head);
    assert(q->tail == tail);
    assert(q->count == count);
    for (int i = 0; i < QUEUE_CAPACITY; ++i) {
        assert(q->slots[i] == slots[i]);
    }
}

static void expect_samples(const int actual[], const int expected[], int count)
{
    for (int i = 0; i < count; ++i) {
        assert(actual[i] == expected[i]);
    }
}

static void check_invalid_text(void)
{
    const char *const invalid[] = {NULL, "", "RUNx", "STOPx", "run", " RUN"};
    const char *const setup[] = {"RUN", "STOP", "RUN"};
    const int expected_slots[4][QUEUE_CAPACITY] = {
        {111, 222, 333}, {START, 222, 333},
        {START, STOP, 333}, {START, STOP, START}
    };
    const struct SampleStats expected_report = {7, 8, 9, 10.0f};
    const int expected_values[] = {20, -999, 30};
    int values[] = {20, -999, 30};

    for (unsigned int occupied = 0; occupied <= QUEUE_CAPACITY; ++occupied) {
        struct IntQueue q = {{111, 222, 333}, 0, 0, 0};
        enum DeviceState state = IDLE;
        struct SampleStats report = {7, 8, 9, 10.0f};
        for (unsigned int i = 0; i < occupied; ++i) {
            enum SubmitResult submitted = submit_command(&q, setup[i]);
            assert(submitted == SUBMIT_OK);
        }
        for (size_t i = 0; i < sizeof invalid / sizeof invalid[0]; ++i) {
            enum SubmitResult submitted = submit_command(&q, invalid[i]);
            assert(submitted == SUBMIT_INVALID);
            expect_queue(&q, expected_slots[occupied], 0,
                         occupied % QUEUE_CAPACITY, occupied);
            assert(state == IDLE);
            assert(sample_stats_equal(report, expected_report) == 1);
            enum CollectResult collected = collect_samples(state, values, 3, &report);
            assert(collected == COLLECT_INACTIVE);
            assert(sample_stats_equal(report, expected_report) == 1);
            expect_samples(values, expected_values, 3);
        }
    }
    puts("INVALID_TEXT_24_CASES=PASS");
}

static void check_full_queue(void)
{
    struct IntQueue q = {{101, 102, 103}, 0, 0, 0};
    enum DeviceState state = RUN;
    struct SampleStats report = {0};
    int values[] = {10, -999, 20, 30};
    const int expected_values[] = {10, -999, 20, 30};
    const struct SampleStats expected_report = {3, 1, 60, 20.0f};
    const char *const setup[] = {"STOP", "RUN", "STOP"};
    const char *const rejected[] = {"RUN", "STOP"};
    const int expected_slots[] = {START, START, STOP};
    enum CollectResult collected = collect_samples(state, values, 4, &report);
    assert(collected == COLLECT_OK);
    assert(sample_stats_equal(report, expected_report) == 1);
    for (size_t i = 0; i < sizeof setup / sizeof setup[0]; ++i) {
        enum SubmitResult submitted = submit_command(&q, setup[i]);
        assert(submitted == SUBMIT_OK);
    }
    int event = -123;
    enum QueueResult popped = queue_pop(&q, &event);
    assert(popped == QUEUE_OK);
    assert(event == STOP);
    enum SubmitResult submitted = submit_command(&q, "RUN");
    assert(submitted == SUBMIT_OK);
    expect_queue(&q, expected_slots, 1, 1, 3);
    for (size_t i = 0; i < sizeof rejected / sizeof rejected[0]; ++i) {
        submitted = submit_command(&q, rejected[i]);
        assert(submitted == SUBMIT_FULL);
        expect_queue(&q, expected_slots, 1, 1, 3);
        assert(state == RUN);
        assert(sample_stats_equal(report, expected_report) == 1);
        expect_samples(values, expected_values, 4);
    }
    puts("FULL_QUEUE_BOTH_COMMANDS=PASS");
}

static void check_wrapped_fifo(void)
{
    struct IntQueue q = {{101, 102, 103}, 0, 0, 0};
    enum DeviceState state = IDLE;
    struct SampleStats report = {7, 8, 9, 10.0f};
    const struct SampleStats old_report = {7, 8, 9, 10.0f};
    const struct SampleStats expected_report = {2, 1, 1, 0.5f};
    const int expected_slots[] = {START, STOP, STOP};
    const int expected_events[] = {STOP, STOP, START};
    int values[] = {0, 1, -999};
    const int expected_values[] = {0, 1, -999};

    enum SubmitResult submitted = submit_command(&q, "RUN");
    assert(submitted == SUBMIT_OK);
    submitted = submit_command(&q, "STOP");
    assert(submitted == SUBMIT_OK);
    int event = -123;
    enum QueueResult popped = queue_pop(&q, &event);
    assert(popped == QUEUE_OK);
    assert(event == START);
    state = device_step(state, (enum DeviceEvent)event);
    assert(state == RUN);
    submitted = submit_command(&q, "STOP");
    assert(submitted == SUBMIT_OK);
    submitted = submit_command(&q, "RUN");
    assert(submitted == SUBMIT_OK);
    expect_queue(&q, expected_slots, 1, 1, 3);
    assert(sample_stats_equal(report, old_report) == 1);

    /* A value copy probes the public FIFO interface without altering q. */
    struct IntQueue probe = q;
    for (int i = 0; i < 3; ++i) {
        popped = queue_pop(&probe, &event);
        assert(popped == QUEUE_OK);
        assert(event == expected_events[i]);
    }
    expect_queue(&probe, expected_slots, 1, 1, 0);
    expect_queue(&q, expected_slots, 1, 1, 3);
    enum QueueResult consumed = device_consume_all(&q, &state);
    assert(consumed == QUEUE_OK);
    assert(state == RUN);
    expect_queue(&q, expected_slots, 1, 1, 0);
    assert(sample_stats_equal(report, old_report) == 1);
    enum CollectResult collected = collect_samples(state, values, 3, &report);
    assert(collected == COLLECT_OK);
    assert(sample_stats_equal(report, expected_report) == 1);
    expect_samples(values, expected_values, 3);
    puts("WRAPPED_FIFO_AND_COLLECTION=PASS");
}

static void check_two_instances(void)
{
    struct IntQueue a = {{41, 42, 43}, 0, 0, 0};
    struct IntQueue b = {{51, 52, 53}, 0, 0, 0};
    enum DeviceState state_a = SAFE;
    enum DeviceState state_b = IDLE;
    struct SampleStats report_a = {2, 0, 50, 25.0f};
    struct SampleStats report_b = {1, 0, -7, -7.0f};
    const struct SampleStats expected_a = {2, 0, 50, 25.0f};
    const struct SampleStats initial_b = {1, 0, -7, -7.0f};
    const struct SampleStats fresh_b = {2, 1, 100, 50.0f};
    const struct SampleStats late_b = {2, 0, 300, 150.0f};
    int samples_a[] = {900, -999, 100};
    int samples_b[] = {40, -999, 60};
    int samples_late_b[] = {100, 200};
    const int expected_samples_a[] = {900, -999, 100};
    const int expected_samples_b[] = {40, -999, 60};
    const int expected_late_b[] = {100, 200};
    const int first_a[] = {START, 42, 43};
    const int first_b[] = {START, 52, 53};
    const int final_a[] = {START, STOP, 43};
    const int final_b[] = {START, STOP, 53};

    enum SubmitResult submitted = submit_command(&a, "RUN");
    assert(submitted == SUBMIT_OK);
    submitted = submit_command(&b, "RUN");
    assert(submitted == SUBMIT_OK);
    enum CollectResult collected = collect_samples(state_a, samples_a, 3, &report_a);
    assert(collected == COLLECT_INACTIVE);
    assert(sample_stats_equal(report_a, expected_a) == 1);
    assert(sample_stats_equal(report_b, initial_b) == 1);
    expect_queue(&a, first_a, 0, 1, 1);
    expect_queue(&b, first_b, 0, 1, 1);
    assert(state_a == SAFE && state_b == IDLE);

    enum QueueResult consumed = device_consume_all(&a, &state_a);
    assert(consumed == QUEUE_OK);
    assert(state_a == SAFE && state_b == IDLE);
    expect_queue(&a, first_a, 1, 1, 0);
    expect_queue(&b, first_b, 0, 1, 1);
    collected = collect_samples(state_a, samples_a, 3, &report_a);
    assert(collected == COLLECT_INACTIVE);
    assert(sample_stats_equal(report_a, expected_a) == 1);
    assert(sample_stats_equal(report_b, initial_b) == 1);

    consumed = device_consume_all(&b, &state_b);
    assert(consumed == QUEUE_OK);
    assert(state_a == SAFE && state_b == RUN);
    collected = collect_samples(state_b, samples_b, 3, &report_b);
    assert(collected == COLLECT_OK);
    assert(sample_stats_equal(report_b, fresh_b) == 1);
    assert(sample_stats_equal(report_a, expected_a) == 1);
    expect_queue(&a, first_a, 1, 1, 0);
    expect_queue(&b, first_b, 1, 1, 0);

    submitted = submit_command(&a, "STOP");
    assert(submitted == SUBMIT_OK);
    submitted = submit_command(&b, "STOP");
    assert(submitted == SUBMIT_OK);
    assert(state_a == SAFE && state_b == RUN);
    collected = collect_samples(state_b, samples_late_b, 2, &report_b);
    assert(collected == COLLECT_OK);
    assert(sample_stats_equal(report_b, late_b) == 1);
    assert(sample_stats_equal(report_a, expected_a) == 1);
    expect_queue(&a, final_a, 1, 2, 1);
    expect_queue(&b, final_b, 1, 2, 1);

    consumed = device_consume_all(&a, &state_a);
    assert(consumed == QUEUE_OK);
    assert(state_a == SAFE && state_b == RUN);
    expect_queue(&a, final_a, 2, 2, 0);
    expect_queue(&b, final_b, 1, 2, 1);
    collected = collect_samples(state_a, NULL, 0, &report_a);
    assert(collected == COLLECT_INACTIVE);
    assert(sample_stats_equal(report_a, expected_a) == 1);
    assert(sample_stats_equal(report_b, late_b) == 1);

    consumed = device_consume_all(&b, &state_b);
    assert(consumed == QUEUE_OK);
    assert(state_a == SAFE && state_b == IDLE);
    collected = collect_samples(state_b, samples_b, 3, &report_b);
    assert(collected == COLLECT_INACTIVE);
    assert(sample_stats_equal(report_b, late_b) == 1);
    assert(sample_stats_equal(report_a, expected_a) == 1);
    expect_queue(&a, final_a, 2, 2, 0);
    expect_queue(&b, final_b, 2, 2, 0);
    expect_samples(samples_a, expected_samples_a, 3);
    expect_samples(samples_b, expected_samples_b, 3);
    expect_samples(samples_late_b, expected_late_b, 2);
    puts("INTERLEAVED_SAFE_RUN_INSTANCES=PASS");
}

static void check_empty_and_result_contract(void)
{
    const enum DeviceState states[] = {BOOT, IDLE, RUN, SAFE};
    const int expected_slots[] = {71, 72, 73};
    const struct SampleStats expected_old = {2, 1, 50, 25.0f};
    const struct SampleStats expected_empty = {0, 0, 0, 0.0f};
    const struct SampleStats expected_invalid = {0, 2, 0, 0.0f};
    const struct SampleStats expected_zero = {2, 0, 0, 0.0f};
    int invalid[] = {-999, -999};
    int zero[] = {-5, 5};
    const int expected_invalid_samples[] = {-999, -999};
    const int expected_zero_samples[] = {-5, 5};

    for (size_t i = 0; i < sizeof states / sizeof states[0]; ++i) {
        struct IntQueue q = {{71, 72, 73}, 2, 2, 0};
        enum DeviceState state = states[i];
        struct SampleStats report = {2, 1, 50, 25.0f};
        enum QueueResult consumed = device_consume_all(&q, &state);
        assert(consumed == QUEUE_EMPTY);
        assert(state == states[i]);
        expect_queue(&q, expected_slots, 2, 2, 0);
        assert(sample_stats_equal(report, expected_old) == 1);

        enum CollectResult collected = collect_samples(state, NULL, 0, &report);
        if (states[i] == RUN) {
            assert(collected == COLLECT_NO_DATA);
            assert(sample_stats_equal(report, expected_empty) == 1);
            collected = collect_samples(state, invalid, 2, &report);
            assert(collected == COLLECT_NO_DATA);
            assert(sample_stats_equal(report, expected_invalid) == 1);
            collected = collect_samples(state, zero, 2, &report);
            assert(collected == COLLECT_OK);
            assert(sample_stats_equal(report, expected_zero) == 1);
        } else {
            assert(collected == COLLECT_INACTIVE);
            assert(sample_stats_equal(report, expected_old) == 1);
        }
        assert(state == states[i]);
        expect_queue(&q, expected_slots, 2, 2, 0);
        expect_samples(invalid, expected_invalid_samples, 2);
        expect_samples(zero, expected_zero_samples, 2);
    }
    puts("EMPTY_CONSUMPTION_ALL_FOUR_STATES=PASS");
    puts("COLLECTION_RESULT_CONTRACT_AND_INPUTS=PASS");
}

int main(void)
{
    check_invalid_text();
    check_full_queue();
    check_wrapped_fifo();
    check_two_instances();
    check_empty_and_result_contract();
    puts("D23_TEACHER_PIPELINE_BOUNDARIES=PASS");
    return 0;
}
