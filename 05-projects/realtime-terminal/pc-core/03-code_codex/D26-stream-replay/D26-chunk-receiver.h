#ifndef D26_CHUNK_RECEIVER_H
#define D26_CHUNK_RECEIVER_H
#include "D24-command-stream.h"
void receive_chunk(struct LineParser *parser, const char bytes[], int count,
                   int reset_at_start);
#endif
