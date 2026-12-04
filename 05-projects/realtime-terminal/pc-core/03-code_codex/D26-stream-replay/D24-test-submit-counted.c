/* Teacher tests only. The student implements D24-submit-counted.c. */
#include "D24-command-stream.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#ifdef NDEBUG
#error D24 counted tests require enabled assertions
#endif

/* Compile ONLY the old submit-command.c with
 * -Dsubmit_command=D24_base_submit_command. This wrapper then observes
 * whether one student adapter call executes the old operation exactly once.
 */
enum SubmitResult D24_base_submit_command(struct IntQueue *q, const char *text);

static unsigned int underlying_submit_calls;

enum SubmitResult submit_command(struct IntQueue *q, const char *text)
{
    underlying_submit_calls++;
    return D24_base_submit_command(q, text);
}

struct CountedFixture {
    struct IntQueue queue;
    struct SubmitCounts counts;
    unsigned int adapter_calls;
};

static void expect_queue_equal(const struct IntQueue *actual,
                               const struct IntQueue *expected)
{
    assert(actual->head == expected->head);
    assert(actual->tail == expected->tail);
    assert(actual->count == expected->count);
    for (unsigned int i = 0; i < QUEUE_CAPACITY; i++) {
        assert(actual->slots[i] == expected->slots[i]);
    }
}

static void expect_submission(struct CountedFixture *fixture,
                              const char *text,
                              enum SubmitResult expected_result,
                              unsigned int expected_full_rejections,
                              unsigned int expected_queue_count)
{
    struct IntQueue before = fixture->queue;
    unsigned int calls_before = underlying_submit_calls;
    enum SubmitResult actual;

    fixture->adapter_calls++;
    assert(fixture->adapter_calls <= 20);
    actual = submit_counted(&fixture->queue, text, &fixture->counts);

    assert(underlying_submit_calls == calls_before + 1);
    assert(actual == expected_result);
    assert(fixture->counts.full_rejections == expected_full_rejections);
    assert(fixture->queue.count == expected_queue_count);
    if (expected_result != SUBMIT_OK) {
        expect_queue_equal(&fixture->queue, &before);
    }
}

static void expect_pop(struct IntQueue *queue, int expected_value)
{
    int value = -1234;
    enum QueueResult actual = queue_pop(queue, &value);

    assert(actual == QUEUE_OK);
    assert(value == expected_value);
}

static void expect_isolated_submission(struct CountedFixture *target,
                                       const char *text,
                                       enum SubmitResult expected_result,
                                       unsigned int expected_full_rejections,
                                       unsigned int expected_queue_count,
                                       const struct CountedFixture *other)
{
    struct CountedFixture other_before = *other;

    expect_submission(target, text, expected_result,
                      expected_full_rejections, expected_queue_count);
    expect_queue_equal(&other->queue, &other_before.queue);
    assert(other->counts.full_rejections
           == other_before.counts.full_rejections);
    assert(other->adapter_calls == other_before.adapter_calls);
}

static void test_original_contract(void)
{
    struct CountedFixture fixture = {0};
    int unchanged_output = -1234;
    enum QueueResult pop_result;

    expect_submission(&fixture, "RUN", SUBMIT_OK, 0, 1);
    expect_submission(&fixture, NULL, SUBMIT_INVALID, 0, 1);
    expect_submission(&fixture, "", SUBMIT_INVALID, 0, 1);
    expect_submission(&fixture, "RUNx", SUBMIT_INVALID, 0, 1);
    expect_submission(&fixture, "STOP", SUBMIT_OK, 0, 2);

    /* The last free slot must accept exactly one STOP. */
    expect_submission(&fixture, "STOP", SUBMIT_OK, 0, 3);
    expect_submission(&fixture, "RUN", SUBMIT_FULL, 1, 3);
    expect_submission(&fixture, "STOP", SUBMIT_FULL, 2, 3);
    expect_submission(&fixture, "RUNx", SUBMIT_INVALID, 2, 3);
    expect_submission(&fixture, NULL, SUBMIT_INVALID, 2, 3);
    expect_submission(&fixture, "", SUBMIT_INVALID, 2, 3);

    expect_pop(&fixture.queue, START);
    assert(fixture.queue.count == 2);
    expect_submission(&fixture, "RUN", SUBMIT_OK, 2, 3);
    expect_pop(&fixture.queue, STOP);
    expect_pop(&fixture.queue, STOP);
    expect_pop(&fixture.queue, START);
    assert(fixture.queue.count == 0);
    pop_result = queue_pop(&fixture.queue, &unchanged_output);
    assert(pop_result == QUEUE_EMPTY);
    assert(unchanged_output == -1234);

    /* Existing nonzero counts survive invalid input and later success. */
    expect_submission(&fixture, "RUNx", SUBMIT_INVALID, 2, 0);
    expect_submission(&fixture, "STOP", SUBMIT_OK, 2, 1);
    expect_pop(&fixture.queue, STOP);
    assert(fixture.queue.count == 0);
    assert(fixture.counts.full_rejections == 2);
    assert(fixture.adapter_calls == 14);
}

static void test_two_instances(void)
{
    struct CountedFixture a = {0};
    struct CountedFixture b = {0};

    expect_isolated_submission(&a, "RUN", SUBMIT_OK, 0, 1, &b);
    expect_isolated_submission(&a, "STOP", SUBMIT_OK, 0, 2, &b);
    expect_isolated_submission(&a, "RUN", SUBMIT_OK, 0, 3, &b);
    expect_isolated_submission(&a, "RUN", SUBMIT_FULL, 1, 3, &b);

    expect_isolated_submission(&b, "STOP", SUBMIT_OK, 0, 1, &a);
    expect_isolated_submission(&b, "RUNx", SUBMIT_INVALID, 0, 1, &a);
    expect_isolated_submission(&b, "RUN", SUBMIT_OK, 0, 2, &a);
    expect_isolated_submission(&b, "STOP", SUBMIT_OK, 0, 3, &a);
    expect_isolated_submission(&b, "STOP", SUBMIT_FULL, 1, 3, &a);
    expect_isolated_submission(&a, "STOP", SUBMIT_FULL, 2, 3, &b);
    expect_isolated_submission(&b, NULL, SUBMIT_INVALID, 1, 3, &a);

    expect_pop(&a.queue, START);
    expect_pop(&a.queue, STOP);
    expect_pop(&a.queue, START);
    expect_pop(&b.queue, STOP);
    expect_pop(&b.queue, START);
    expect_pop(&b.queue, STOP);
    assert(a.queue.count == 0 && b.queue.count == 0);
    assert(a.counts.full_rejections == 2);
    assert(b.counts.full_rejections == 1);
    assert(a.adapter_calls == 5 && b.adapter_calls == 6);
}

int main(void)
{
    test_original_contract();
    test_two_instances();
    assert(underlying_submit_calls == 25);
    puts("D24_SUBMIT_COUNTED_CHECKS=PASS original_calls=14 a_calls=5 b_calls=6");
    return 0;
}
