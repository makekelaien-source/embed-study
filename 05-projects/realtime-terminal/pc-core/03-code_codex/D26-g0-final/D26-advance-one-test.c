/* Teacher oracle; no repaired implementation is included here. */
#include "D26-advance-one.h"
#include <stdio.h>

static int same_queue(const struct IntQueue *a, const struct IntQueue *b)
{
    if (a->head != b->head || a->tail != b->tail || a->count != b->count) return 0;
    for (unsigned int i = 0; i < QUEUE_CAPACITY; ++i) {
        if (a->slots[i] != b->slots[i]) return 0;
    }
    return 1;
}

int main(void)
{
    const enum DeviceState states[] = {BOOT, IDLE, RUN, SAFE};
    const enum DeviceEvent events[] = {READY, START, STOP, FAULT, RESET};
    const enum DeviceState expected[4][5] = {
        {IDLE, BOOT, BOOT, SAFE, BOOT},
        {IDLE, RUN, IDLE, SAFE, IDLE},
        {RUN, RUN, IDLE, SAFE, RUN},
        {SAFE, SAFE, SAFE, SAFE, BOOT}
    };
    int checks = 0;
    int failures = 0;
    for (int i = 0; i < 4; ++i) {
        struct IntQueue q = {0};
        struct IntQueue before = q;
        enum DeviceState state = states[i];
        enum QueueResult got = advance_one(&q, &state);
        ++checks;
        if (got != QUEUE_EMPTY || state != states[i] || !same_queue(&q, &before)) {
            ++failures;
            printf("FAIL empty initial=%d result=%d state=%d expected_state=%d\n",
                   states[i], got, state, states[i]);
        }
    }
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 5; ++j) {
            struct IntQueue q = {0};
            enum DeviceState state = states[i];
            enum QueueResult first = queue_push(&q, events[j]);
            enum QueueResult second = queue_push(&q, STOP);
            if (first != QUEUE_OK || second != QUEUE_OK) return 2;
            struct IntQueue before = q;
            enum QueueResult got = advance_one(&q, &state);
            ++checks;
            int ok = got == QUEUE_OK && state == expected[i][j] && q.count == 1 &&
                     q.tail == before.tail && q.head == (before.head + 1) % QUEUE_CAPACITY;
            for (unsigned int k = 0; k < QUEUE_CAPACITY; ++k) {
                if (q.slots[k] != before.slots[k]) ok = 0;
            }
            int remaining = -1;
            enum QueueResult popped = queue_pop(&q, &remaining);
            if (popped != QUEUE_OK || remaining != STOP || q.count != 0) ok = 0;
            if (!ok) {
                ++failures;
                printf("FAIL queued state_index=%d event_index=%d\n", i, j);
            }
        }
    }
    struct IntQueue q = {0};
    const enum DeviceEvent chain[] = {START, STOP, START};
    const enum DeviceState chain_states[] = {RUN, IDLE, RUN};
    enum DeviceState state = IDLE;
    for (int i = 0; i < 3; ++i) {
        enum QueueResult pushed = queue_push(&q, chain[i]);
        if (pushed != QUEUE_OK) return 2;
    }
    for (int i = 0; i < 3; ++i) {
        enum QueueResult got = advance_one(&q, &state);
        ++checks;
        if (got != QUEUE_OK || state != chain_states[i] || q.count != (unsigned int)(2-i)) {
            ++failures;
            printf("FAIL chain index=%d\n", i);
        }
    }
    struct IntQueue other = {0};
    enum QueueResult pushed = queue_push(&other, RESET);
    if (pushed != QUEUE_OK) return 2;
    struct IntQueue other_before = other;
    enum DeviceState other_state = SAFE;
    pushed = queue_push(&q, STOP);
    if (pushed != QUEUE_OK) return 2;
    enum QueueResult got = advance_one(&q, &state);
    ++checks;
    if (got != QUEUE_OK || state != IDLE || q.count != 0 ||
        other_state != SAFE || !same_queue(&other, &other_before)) {
        ++failures;
        puts("FAIL isolation");
    }
    printf("ADVANCE_ONE checks=%d failures=%d\n", checks, failures);
    return failures == 0 ? 0 : 1;
}
