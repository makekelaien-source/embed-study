#include "D26-chunk-receiver.h"
#include <stdio.h>

void receive_chunk(struct LineParser *parser, const char bytes[], int count,
                   int reset_at_start)
{
    if (reset_at_start == 1) {
        parser->length = 0;
        parser->dropping = 0;
    }
    char out[D24_LINE_PAYLOAD_CAPACITY + 1] = {0};
    for (int i = 0; i < count; ++i) {
        enum LineResult result = line_feed(parser, bytes[i], out);
        if (result == LINE_READY) {
            printf("READY %s\n", out);
        } else if (result == LINE_REJECTED) {
            printf("REJECTED\n");
        }
    }
}
