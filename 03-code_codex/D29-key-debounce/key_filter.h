#ifndef D29_KEY_FILTER_H
#define D29_KEY_FILTER_H

struct key_filter {
    int stable;
    int candidate;
    unsigned int since_ms;
};

int key_stable_level(struct key_filter *filter, unsigned int now_ms, int raw);

#endif
