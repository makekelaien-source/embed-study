/* Teacher runner: argv[1] is 0/1; following arguments are exact chunks. */
#include "D26-chunk-receiver.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
int main(int argc, char *argv[])
{
    if (argc < 3 || (strcmp(argv[1], "0") != 0 && strcmp(argv[1], "1") != 0)) return 2;
    int reset_at_start = atoi(argv[1]);
    struct LineParser parser = {0};
    for (int i = 2; i < argc; ++i) {
        receive_chunk(&parser, argv[i], (int)strlen(argv[i]), reset_at_start);
        fprintf(stderr, "after_chunk=%d length=%u dropping=%d\n", i-1, parser.length, parser.dropping);
    }
    return 0;
}
