#include "D19-ring-queue.h"
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL line=%d check=%s\n",__LINE__,#x); return 1; } } while (0)
int main(void) {
    struct IntQueue q = {0};
    int out = 73;
    CHECK(queue_push(&q,1)==QUEUE_OK);
    CHECK(queue_push(&q,2)==QUEUE_OK);
    CHECK(queue_push(&q,3)==QUEUE_OK);
    CHECK(queue_pop(&q,&out)==QUEUE_OK); CHECK(out==1);
    printf("pop=%d\n",out);
    CHECK(queue_pop(&q,&out)==QUEUE_OK); CHECK(out==2);
    printf("pop=%d\n",out);
    CHECK(queue_push(&q,4)==QUEUE_OK);
    CHECK(queue_push(&q,5)==QUEUE_OK);
    CHECK(q.count==3);
    struct IntQueue before=q;
    enum QueueResult rejected=queue_push(&q,6);
    CHECK(rejected==QUEUE_FULL);
    CHECK(q.head==before.head && q.tail==before.tail && q.count==before.count);
    for (unsigned int i=0;i<QUEUE_CAPACITY;++i) CHECK(q.slots[i]==before.slots[i]);
    printf("reject6=FULL count=%u head=%u tail=%u preserved=YES\n",q.count,q.head,q.tail);
    for (int expected=3;expected<=5;++expected) {
        CHECK(queue_pop(&q,&out)==QUEUE_OK); CHECK(out==expected);
        printf("remaining_pop=%d\n",out);
    }
    out=73;
    CHECK(queue_pop(&q,&out)==QUEUE_EMPTY); CHECK(out==73); CHECK(q.count==0);
    puts("empty=EMPTY out=73 count=0\nD25_WRAP_FULL=PASS");
    return 0;
}
