#ifndef D24_COMMAND_STREAM_H
#define D24_COMMAND_STREAM_H
#include "../D22-command-pipeline/submit-command.h"
enum { D24_LINE_PAYLOAD_CAPACITY = 4 };
enum LineResult { LINE_WAIT, LINE_READY, LINE_REJECTED };
struct LineParser {
    char text[D24_LINE_PAYLOAD_CAPACITY + 1];
    unsigned int length;
    int dropping;
};
struct SubmitCounts {
    unsigned int full_rejections;
};
enum LineResult line_feed(struct LineParser *parser, char ch,
                          char out[D24_LINE_PAYLOAD_CAPACITY + 1]);
enum SubmitResult submit_counted(struct IntQueue *q, const char *text,
                                 struct SubmitCounts *counts);
#endif
