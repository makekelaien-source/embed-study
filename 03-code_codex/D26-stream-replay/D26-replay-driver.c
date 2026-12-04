/* Teacher black-box replay harness; reuses the student's existing modules. */
#include "D24-command-stream.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc < 4) return 2;
    const char *bytes = argv[1];
    int length = (int)strlen(bytes);
    int consume_at = atoi(argv[2]);
    if (consume_at <= 0 || consume_at > length) return 2;
    int sum = 0;
    for (int i = 3; i < argc; ++i) {
        int size = atoi(argv[i]);
        if (size <= 0 || size > length - sum) return 2;
        sum += size;
    }
    if (sum != length) return 2;
    struct LineParser parser = {0};
    struct IntQueue queue = {0};
    struct SubmitCounts counts = {0};
    char out[D24_LINE_PAYLOAD_CAPACITY + 1] = {0};
    int offset = 0;
    unsigned int rejected = 0;
    for (int block = 3; block < argc; ++block) {
        int size = atoi(argv[block]);
        for (int j = 0; j < size; ++j) {
            enum LineResult result = line_feed(&parser, bytes[offset], out);
            ++offset;
            if (result == LINE_READY) {
                enum SubmitResult submitted = submit_counted(&queue, out, &counts);
                printf("at=%d ready=%s submit=%d\n", offset, out, submitted);
            } else if (result == LINE_REJECTED) {
                ++rejected;
                printf("at=%d rejected\n", offset);
            }
            if (offset == consume_at) {
                int event = -1;
                enum QueueResult popped = queue_pop(&queue, &event);
                printf("at=%d pop_result=%d event=%d\n", offset, popped, event);
            }
        }
    }
    printf("final count=%u full=%u rejected=%u parser_length=%u dropping=%d\n",
           queue.count, counts.full_rejections, rejected, parser.length, parser.dropping);
    printf("remaining:");
    while (queue.count > 0) {
        int event = -1;
        if (queue_pop(&queue, &event) != QUEUE_OK) return 3;
        printf(" %d", event);
    }
    printf("\n");
    return 0;
}
