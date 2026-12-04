/* Teacher tests for the D24 printable-ASCII/LF RUN/STOP-only final contract; adapted from the preserved text-v0 suite.
 * The student implements D24-line-feed.c. No target implementation is here.
 * Every input array below has an explicit byte count; no trailing C-string
 * terminator is submitted to line_feed.
 */
#include "D24-command-stream.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#ifdef NDEBUG
#error D24 line tests require enabled assertions
#endif

enum { OUTPUT_GUARD_BYTES = 4, TRACE_CAPACITY = 32 };

struct GuardedOutput {
    unsigned char before[OUTPUT_GUARD_BYTES];
    char text[D24_LINE_PAYLOAD_CAPACITY + 1];
    unsigned char after[OUTPUT_GUARD_BYTES];
};

struct LineFixture {
    struct LineParser parser;
    struct GuardedOutput output;
    unsigned int waits;
    unsigned int ready;
    unsigned int rejected;
};

struct TraceEntry {
    enum LineResult result;
    char ready_text[D24_LINE_PAYLOAD_CAPACITY + 1];
};

struct FeedTrace {
    struct TraceEntry entries[TRACE_CAPACITY];
    size_t count;
};

static struct LineFixture make_fixture(void)
{
    struct LineFixture fixture = {0};
    const char initial[] = {'K', 'E', 'E', 'P', '\0'};

    for (size_t i = 0; i < OUTPUT_GUARD_BYTES; ++i) {
        fixture.output.before[i] = 0xA5;
        fixture.output.after[i] = 0x5A;
    }
    memcpy(fixture.output.text, initial, sizeof initial);
    return fixture;
}

static void expect_output_guards(const struct GuardedOutput *output)
{
    for (size_t i = 0; i < OUTPUT_GUARD_BYTES; ++i) {
        assert(output->before[i] == 0xA5);
        assert(output->after[i] == 0x5A);
    }
}

static enum LineResult feed_checked(struct LineFixture *fixture, char ch)
{
    char old_output[D24_LINE_PAYLOAD_CAPACITY + 1];
    enum LineResult result;

    assert((ch >= ' ' && ch <= '~') || ch == '\n');
    expect_output_guards(&fixture->output);
    memcpy(old_output, fixture->output.text, sizeof old_output);
    result = line_feed(&fixture->parser, ch, fixture->output.text);

    assert(result == LINE_WAIT || result == LINE_READY
           || result == LINE_REJECTED);
    assert(fixture->parser.length <= D24_LINE_PAYLOAD_CAPACITY);
    assert(fixture->parser.dropping == 0 || fixture->parser.dropping == 1);
    expect_output_guards(&fixture->output);
    if (result == LINE_WAIT) {
        fixture->waits++;
        assert(memcmp(fixture->output.text, old_output,
                      sizeof old_output) == 0);
    } else if (result == LINE_READY) {
        const char *terminator = memchr(fixture->output.text, '\0',
                                        sizeof fixture->output.text);
        fixture->ready++;
        assert(strcmp(fixture->output.text, "RUN") == 0 || strcmp(fixture->output.text, "STOP") == 0);
        assert(ch == '\n');
        assert(terminator != NULL);
        assert(terminator > fixture->output.text);
        assert((size_t)(terminator - fixture->output.text)
               <= D24_LINE_PAYLOAD_CAPACITY);
        assert(fixture->parser.length == 0);
        assert(fixture->parser.dropping == 0);
    } else {
        fixture->rejected++;
        assert(ch == '\n');
        assert(memcmp(fixture->output.text, old_output,
                      sizeof old_output) == 0);
        assert(fixture->parser.length == 0);
        assert(fixture->parser.dropping == 0);
    }
    return result;
}

static void expect_step(struct LineFixture *fixture, char ch,
                        enum LineResult expected)
{
    enum LineResult actual = feed_checked(fixture, ch);
    assert(actual == expected);
}

static void expect_ready_text(const struct LineFixture *fixture,
                              const char *expected)
{
    /* Only called after feed_checked has verified a READY terminator. */
    assert(strcmp(fixture->output.text, expected) == 0);
}

static void test_run_bytewise(void)
{
    struct LineFixture fixture = make_fixture();

    expect_step(&fixture, 'R', LINE_WAIT);
    assert(fixture.parser.length == 1 && fixture.parser.dropping == 0);
    expect_step(&fixture, 'U', LINE_WAIT);
    assert(fixture.parser.length == 2 && fixture.parser.dropping == 0);
    expect_step(&fixture, 'N', LINE_WAIT);
    assert(fixture.parser.length == 3 && fixture.parser.dropping == 0);
    expect_step(&fixture, '\n', LINE_READY);
    expect_ready_text(&fixture, "RUN");
    assert(fixture.waits == 3 && fixture.ready == 1 && fixture.rejected == 0);
}

static void test_stop_and_unknown_frame(void)
{
    struct LineFixture fixture = make_fixture();
    const char stop[] = {'S', 'T', 'O', 'P'};
    const char unknown[] = {'G', 'O', '!', '!'};

    for (size_t i = 0; i < sizeof stop; ++i) {
        expect_step(&fixture, stop[i], LINE_WAIT);
        assert(fixture.parser.length == i + 1);
        assert(fixture.parser.dropping == 0);
    }
    /* LF as the fifth input completes a valid four-character payload. */
    expect_step(&fixture, '\n', LINE_READY);
    expect_ready_text(&fixture, "STOP");
    for (size_t i = 0; i < sizeof unknown; ++i) {
        expect_step(&fixture, unknown[i], LINE_WAIT);
    }
    expect_step(&fixture, '\n', LINE_REJECTED);
    expect_ready_text(&fixture, "STOP");
    assert(fixture.ready == 1 && fixture.rejected == 1);
}

static void test_empty_and_minimum_frame(void)
{
    struct LineFixture fixture = make_fixture();

    expect_step(&fixture, '\n', LINE_REJECTED);
    expect_step(&fixture, '!', LINE_WAIT);
    expect_step(&fixture, '\n', LINE_REJECTED);
    assert(memcmp(fixture.output.text, "KEEP", 5) == 0);
    /* Rejection also preserves the previous valid output, byte for byte. */
    expect_step(&fixture, '\n', LINE_REJECTED);
    assert(memcmp(fixture.output.text, "KEEP", 5) == 0);
    assert(fixture.ready == 0 && fixture.rejected == 3);
}

static void test_overlong_and_recovery(void)
{
    struct LineFixture fixture = make_fixture();
    const char first_four[] = {'R', 'U', 'N', 'x'};
    const char discarded[] = {'S', 'T', 'O', 'P', 'R', 'U', 'N'};
    const char recovery[] = {'S', 'T', 'O', 'P'};

    for (size_t i = 0; i < sizeof first_four; ++i) {
        expect_step(&fixture, first_four[i], LINE_WAIT);
        assert(fixture.parser.length == i + 1);
        assert(fixture.parser.dropping == 0);
    }
    expect_step(&fixture, 'x', LINE_WAIT);
    assert(fixture.parser.dropping == 1);
    for (size_t i = 0; i < sizeof discarded; ++i) {
        expect_step(&fixture, discarded[i], LINE_WAIT);
        assert(fixture.parser.dropping == 1);
        assert(fixture.rejected == 0 && fixture.ready == 0);
    }
    expect_step(&fixture, '\n', LINE_REJECTED);
    assert(fixture.rejected == 1 && fixture.ready == 0);
    for (size_t i = 0; i < sizeof recovery; ++i) {
        expect_step(&fixture, recovery[i], LINE_WAIT);
    }
    expect_step(&fixture, '\n', LINE_READY);
    expect_ready_text(&fixture, "STOP");
    assert(fixture.rejected == 1 && fixture.ready == 1);
}

static void feed_chunk(struct LineFixture *fixture, const char *bytes,
                       size_t length, struct FeedTrace *trace)
{
    for (size_t i = 0; i < length; ++i) {
        enum LineResult result = feed_checked(fixture, bytes[i]);
        struct TraceEntry *entry;

        assert(trace->count < TRACE_CAPACITY);
        entry = &trace->entries[trace->count];
        entry->result = result;
        if (result == LINE_READY) {
            size_t payload_length = strlen(fixture->output.text);
            memcpy(entry->ready_text, fixture->output.text,
                   payload_length + 1);
        }
        trace->count++;
    }
}

static void expect_same_trace(const struct FeedTrace *a,
                              const struct FeedTrace *b)
{
    assert(a->count == b->count);
    for (size_t i = 0; i < a->count; ++i) {
        assert(a->entries[i].result == b->entries[i].result);
        if (a->entries[i].result == LINE_READY) {
            assert(strcmp(a->entries[i].ready_text,
                          b->entries[i].ready_text) == 0);
        }
    }
}

static void test_continuous_frames_and_chunks(void)
{
    const char bytes[] = {
        'R', 'U', 'N', '\n', 'S', 'T', 'O', 'P', '\n',
        'R', 'U', 'N', 'x', 'x', '\n', '!', '\n',
        'G', 'O', '!', '!', '\n'
    };
    const enum LineResult expected[] = {
        LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_READY,
        LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_READY,
        LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_REJECTED,
        LINE_WAIT, LINE_REJECTED,
        LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_WAIT, LINE_REJECTED
    };
    const char *ready_texts[] = {"RUN", "STOP"};
    const size_t chunk_sizes[] = {2, 1, 4, 3, 2, 1, 5, 4};
    struct LineFixture whole = make_fixture();
    struct LineFixture bytewise = make_fixture();
    struct LineFixture split = make_fixture();
    struct FeedTrace whole_trace = {0};
    struct FeedTrace byte_trace = {0};
    struct FeedTrace split_trace = {0};
    size_t offset = 0;
    size_t ready_index = 0;

    assert(sizeof expected / sizeof expected[0] == sizeof bytes);
    feed_chunk(&whole, bytes, sizeof bytes, &whole_trace);
    for (size_t i = 0; i < sizeof bytes; ++i) {
        feed_chunk(&bytewise, &bytes[i], 1, &byte_trace);
    }
    for (size_t i = 0; i < sizeof chunk_sizes / sizeof chunk_sizes[0]; ++i) {
        assert(offset + chunk_sizes[i] <= sizeof bytes);
        feed_chunk(&split, &bytes[offset], chunk_sizes[i], &split_trace);
        offset += chunk_sizes[i];
    }
    assert(offset == sizeof bytes);
    assert(whole_trace.count == sizeof bytes);
    for (size_t i = 0; i < sizeof bytes; ++i) {
        assert(whole_trace.entries[i].result == expected[i]);
        if (expected[i] == LINE_READY) {
            assert(ready_index < sizeof ready_texts / sizeof ready_texts[0]);
            assert(strcmp(whole_trace.entries[i].ready_text,
                          ready_texts[ready_index]) == 0);
            ready_index++;
        }
    }
    assert(ready_index == sizeof ready_texts / sizeof ready_texts[0]);
    expect_same_trace(&whole_trace, &byte_trace);
    expect_same_trace(&whole_trace, &split_trace);
    assert(whole.ready == 2 && whole.rejected == 3 && whole.waits == 17);
    assert(bytewise.ready == 2 && bytewise.rejected == 3);
    assert(split.ready == 2 && split.rejected == 3);
}

static void expect_fixture_unchanged(const struct LineFixture *actual,
                                    const struct LineFixture *before)
{
    assert(actual->parser.length == before->parser.length);
    assert(actual->parser.dropping == before->parser.dropping);
    /* Raw byte comparisons do not interpret parser.text as a C string. */
    assert(memcmp(actual->parser.text, before->parser.text,
                  sizeof actual->parser.text) == 0);
    assert(memcmp(actual->output.text, before->output.text,
                  sizeof actual->output.text) == 0);
    expect_output_guards(&actual->output);
    assert(actual->waits == before->waits);
    assert(actual->ready == before->ready);
    assert(actual->rejected == before->rejected);
}

static void expect_isolated_step(struct LineFixture *target, char ch,
                                 enum LineResult expected,
                                 const struct LineFixture *other)
{
    struct LineFixture other_before = *other;
    expect_step(target, ch, expected);
    expect_fixture_unchanged(other, &other_before);
}

static void test_two_instances(void)
{
    struct LineFixture a = make_fixture();
    struct LineFixture b = make_fixture();
    const char overlong[] = {'1', '2', '3', '4', '5'};

    expect_isolated_step(&a, 'R', LINE_WAIT, &b);
    expect_isolated_step(&b, 'S', LINE_WAIT, &a);
    expect_isolated_step(&a, 'U', LINE_WAIT, &b);
    expect_isolated_step(&b, 'T', LINE_WAIT, &a);
    expect_isolated_step(&a, 'N', LINE_WAIT, &b);
    expect_isolated_step(&a, '\n', LINE_READY, &b);
    expect_ready_text(&a, "RUN");
    expect_isolated_step(&b, 'O', LINE_WAIT, &a);
    expect_isolated_step(&b, 'P', LINE_WAIT, &a);
    expect_isolated_step(&b, '\n', LINE_READY, &a);
    expect_ready_text(&b, "STOP");

    for (size_t i = 0; i < sizeof overlong; ++i) {
        expect_isolated_step(&a, overlong[i], LINE_WAIT, &b);
    }
    assert(a.parser.dropping == 1);
    expect_isolated_step(&b, 'R', LINE_WAIT, &a);
    expect_isolated_step(&b, 'U', LINE_WAIT, &a);
    expect_isolated_step(&b, 'N', LINE_WAIT, &a);
    expect_isolated_step(&b, '\n', LINE_READY, &a);
    expect_ready_text(&b, "RUN");
    expect_isolated_step(&a, '\n', LINE_REJECTED, &b);
    expect_isolated_step(&a, '!', LINE_WAIT, &b);
    expect_isolated_step(&a, '\n', LINE_REJECTED, &b);
    expect_ready_text(&a, "RUN");
    assert(a.ready == 1 && a.rejected == 2);
    assert(b.ready == 2 && b.rejected == 0);
}

int main(void)
{
    test_run_bytewise();
    test_stop_and_unknown_frame();
    test_empty_and_minimum_frame();
    test_overlong_and_recovery();
    test_continuous_frames_and_chunks();
    test_two_instances();
    puts("D26_LINE_FEED_CHECKS=PASS RUN_STOP_only groups=6");
    return 0;
}
