# D26｜指定故障的揭错测试

目标：学生设计能区分保留跨块上下文与每块清零上下文的测试，并在运行前解释差异。故障在上层receive_chunk，每次新块开始reset_at_start=1时只重置length/dropping；0为正常保留。两版本初始各自有struct LineParser parser={0}，同一版本所有块复用同一对象；bytes/count覆盖该次实际字节，不送C字符串结尾空字符，指针/长度有效由教师驱动保证。

已有类型容量4，text[5]为存储，length为已积累长度，dropping0正常收集/1丢弃超长行直到LF。LINE_WAIT=0，没有完整行结果，不展示out；LINE_READY=1，仅RUN/STOP完整合法行，out为该命令；LINE_REJECTED=2，不合法行到LF结束，out不产生新命令。驱动READY打印READY 命令，REJECTED打印REJECTED，WAIT不输出。每块清length不会抹掉所有旧字节，但使后续从下标0重新写，逻辑上丢弃未完成前缀。

教师预检严格C11 build0/run0：完整STOP+LF两模式均READY STOP；此前讲过的RU与N+LF正常READY RUN、故障REJECTED。回执D26-chunk-diagnosis-preflight.json。学生目标两块STOP+LF变式尚未选择/运行，不提前给出其具体切块答案。

学生任务：把STOP\n分成两块、切在STOP内部，先给两块精确字节及正常版/故障版各自输出，再解释第二块开始时丢掉什么信息；教师后续按学生原输入运行。同一题故障模式已明确，属示范后的等价迁移，不记H0独立发现根因。无新核心代码作业，不创建空白学生源码。

## 实际依赖与教师接收函数

### D24-command-stream.h

```c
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

```

### D24-line-feed.c

```c
#include "D24-command-stream.h"
#include <stdio.h>
#include <string.h>
/*逐个输入ch，攒到了RUN STOP，就写到OUT*/
enum LineResult line_feed( struct LineParser *parser, char ch, char out[D24_LINE_PAYLOAD_CAPACITY + 1]){
    if (parser->dropping == 1)
    {
        if (ch == '\n')
        {
            parser->length = 0;
            parser->dropping = 0;
            return LINE_REJECTED;
        }
        return LINE_WAIT ;
    }
    parser->text[parser->length] = ch ;
    parser->length ++ ;
    if (parser->length == 5 && parser->text[parser->length-1] != '\n')
    {
        parser->length = 0;
        parser->dropping = 1;
        return LINE_WAIT;
    }else if (ch == '\n')
    {
        parser->text[parser->length-1] = '\0'; 
        parser->length = 0 ;
        if (strncmp (parser->text , "RUN",4) == 0 || strncmp (parser->text , "STOP",5) == 0)
        {
            for (int i = 0; i < D24_LINE_PAYLOAD_CAPACITY+1; i++)
            {
                out[i] = parser->text[i];
                if (parser->text[i] == '\0')
                {
                    break;
                } 
            }
            parser->dropping = 0;
            return LINE_READY;
        }
        else {
            parser->dropping = 0;
            parser->length = 0;
            return LINE_REJECTED;
        }
    }else return LINE_WAIT ;
}
```

### D26-chunk-receiver.c

```c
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

```
