#include "D24-command-stream.h"
#include <assert.h>
#include <stdio.h>
struct FeedDemo { unsigned int calls; char last; };
static void observe(struct FeedDemo *context, char ch)
{
    context->calls++;
    context->last = ch;
}
int main(void)
{
    struct FeedDemo context = {0};
    const char first[] = "RU";
    const char second[] = "N\n";
    for (int i = 0; i < 2; i++) { observe(&context, first[i]); }
    assert(context.calls == 2 && context.last == 'U');
    for (int i = 0; i < 2; i++) { observe(&context, second[i]); }
    assert(context.calls == 4 && context.last == '\n');
    puts("D24_CONTEXT_DEMO=PASS chunks=2 bytes=4 last=LF");
    return 0;
}
