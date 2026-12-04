/* Teacher integration test. Existing student module bodies are unchanged. */
#include "D24-command-stream.h"
#include "../D26-caller-integration/D26-caller.h"
#include "../D26-caller-integration/stats-equal.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2) return 2;
    int mode = atoi(argv[1]);
    if (mode < 0 || mode > 2) return 2;
    const char bytes[] = "RUN\nSTOP\nRUN\n";
    const int split[] = {2, 8, 3};
    struct LineParser parser = {0};
    struct IntQueue queue = {0};
    struct SubmitCounts counts = {0};
    enum DeviceState state = IDLE;
    struct SampleStats report = {2, 1, 30, 15.0f};
    char out[D24_LINE_PAYLOAD_CAPACITY + 1] = {0};
    int offset = 0;
    int ready = 0;
    int rejected = 0;
    int blocks = mode == 0 ? 1 : (mode == 1 ? 3 : 13);
    for (int block = 0; block < blocks; ++block) {
        int size = mode == 0 ? 13 : (mode == 1 ? split[block] : 1);
        for (int j = 0; j < size; ++j) {
            enum LineResult result = line_feed(&parser, bytes[offset++], out);
            if (result == LINE_READY) {
                ++ready;
                enum SubmitResult submitted = submit_counted(&queue, out, &counts);
                if (submitted != SUBMIT_OK) return 3;
            } else if (result == LINE_REJECTED) {
                ++rejected;
            }
        }
    }
    if (offset != 13 || ready != 3 || rejected != 0 || queue.count != 3 ||
        counts.full_rejections != 0 || parser.length != 0 || parser.dropping != 0) return 4;

    const int samples[] = {42, -999, 18};
    const struct SampleStats valid_report = {2, 1, 60, 30.0f};
    const struct SampleStats empty_report = {0};
    int event = -1;
    enum QueueResult popped = queue_pop(&queue, &event);
    if (popped != QUEUE_OK || event != START || queue.count != 2) return 5;
    state = device_step(state, event);
    enum CollectResult collected = collect_and_print(state, samples, 3, &report);
    if (state != RUN || collected != COLLECT_OK ||
        !sample_stats_equal(report, valid_report)) return 6;

    popped = queue_pop(&queue, &event);
    if (popped != QUEUE_OK || event != STOP || queue.count != 1) return 7;
    state = device_step(state, event);
    collected = collect_and_print(state, NULL, 2, &report);
    if (state != IDLE || collected != COLLECT_BAD_ARGUMENT ||
        !sample_stats_equal(report, valid_report)) return 8;

    collected = collect_and_print(state, samples, 3, &report);
    if (state != IDLE || queue.count != 1 || collected != COLLECT_INACTIVE ||
        !sample_stats_equal(report, valid_report)) return 9;

    popped = queue_pop(&queue, &event);
    if (popped != QUEUE_OK || event != START || queue.count != 0) return 10;
    state = device_step(state, event);
    collected = collect_and_print(state, NULL, 0, &report);
    if (state != RUN || collected != COLLECT_NO_DATA ||
        !sample_stats_equal(report, empty_report)) return 11;
    if (samples[0] != 42 || samples[1] != -999 || samples[2] != 18 ||
        counts.full_rejections != 0) return 12;
    puts("D26_END_TO_END=PASS steps=4");
    return 0;
}
