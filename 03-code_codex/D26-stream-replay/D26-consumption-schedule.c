/* Teacher schedule experiment. Mode 0 waits; mode 1 consumes once at byte 12. */
#include "D24-command-stream.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[])
{
    if (argc != 2 || (strcmp(argv[1], "0") != 0 && strcmp(argv[1], "1") != 0)) return 2;
    int mode = atoi(argv[1]);
    const char *chunks[] = {"RUN\nRUN\nRUN\n", "STOP\n"};
    struct LineParser parser = {0};
    struct IntQueue queue = {0};
    struct SubmitCounts counts = {0};
    enum DeviceState state = IDLE;
    char out[D24_LINE_PAYLOAD_CAPACITY + 1] = {0};
    unsigned int rejected = 0;
    unsigned int accepted = 0;
    unsigned int consumed = 0;
    int offset = 0;
    for (int block = 0; block < 2; ++block) {
        for (size_t i = 0; i < strlen(chunks[block]); ++i) {
            enum LineResult result = line_feed(&parser, chunks[block][i], out);
            ++offset;
            if (result == LINE_READY) {
                enum SubmitResult submitted = submit_counted(&queue, out, &counts);
                if (submitted == SUBMIT_OK) ++accepted;
                else if (submitted != SUBMIT_FULL) return 3;
                printf("at=%d command=%s submit=%d\n", offset, out, submitted);
            } else if (result == LINE_REJECTED) {
                ++rejected;
            }
        }
        if (mode == 1 && block == 0) {
            int event = -1;
            enum QueueResult result = queue_pop(&queue, &event);
            if (result != QUEUE_OK) return 4;
            state = device_step(state, event);
            ++consumed;
            printf("at=%d consumed=%d state=%d\n", offset, event, state);
        }
    }
    while (queue.count > 0) {
        int event = -1;
        enum QueueResult result = queue_pop(&queue, &event);
        if (result != QUEUE_OK) return 5;
        state = device_step(state, event);
        ++consumed;
        printf("at=%d consumed=%d state=%d\n", offset, event, state);
    }
    printf("final state=%d accepted=%u consumed=%u full=%u rejected=%u count=%u\n",
           state, accepted, consumed, counts.full_rejections, rejected, queue.count);
    return 0;
}
