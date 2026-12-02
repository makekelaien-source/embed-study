#include "D24-command-stream.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void run(unsigned int limit)
{
    const char *chunks[] = {"RU", "N\nRUN\n", "STOPXRUN\nGO\nRUN\n", "RUN\n"};
    const enum LineResult line_expected[] = {
        LINE_READY, LINE_READY, LINE_REJECTED, LINE_REJECTED, LINE_READY, LINE_READY
    };
    struct LineParser parser = {0};
    struct IntQueue q = {0};
    struct SubmitCounts counts = {0};
    char out[5] = "STOP";
    unsigned int submissions = 0, endings = 0;

    for (unsigned int i = 0; i < limit; i++) {
        for (const char *ch = chunks[i]; *ch; ch++) {
            char before[5];
            memcpy(before, out, sizeof before);
            enum LineResult line = line_feed(&parser, *ch, out);
            assert(parser.length <= 4);
            if (*ch == '\n') {
                assert(line == line_expected[endings]);
                endings++;
                assert(parser.length == 0 && parser.dropping == 0);
            } else {
                assert(line == LINE_WAIT);
            }
            if (line == LINE_READY) {
                assert(memcmp(out, "RUN", 4) == 0);
                enum SubmitResult result = submit_counted(&q, out, &counts);
                assert(result == (submissions < 3 ? SUBMIT_OK : SUBMIT_FULL));
                submissions++;
            } else {
                assert(memcmp(out, before, sizeof before) == 0);
            }
        }
        if (i == 0) {
            assert(q.count == 0 && counts.full_rejections == 0);
        }
    }
    assert(endings == limit + 2);
    assert(submissions == limit);
    assert(q.count == 3 && counts.full_rejections == limit - 3);
    for (unsigned int i = 0; i < 3; i++) {
        int event;
        enum QueueResult result = queue_pop(&q, &event);
        assert(result == QUEUE_OK && event == START);
    }
}

int main(void)
{
    run(3);
    run(4);
    puts("D24_ARCHIVE_CHECK=PASS");
    return 0;
}
