# D24｜G0错误契约与增量文本接收

第一阶段L6，继续连续C。下一实际学习日使用D24编号，日期和起止以开课真实采时为准。本文件是备课，不是已授或独立通过证据。

当前L目标：多文件/Make/断言、链表生命周期与PC模块集成，按G0的A01–A03逐项补验。已覆盖统计门控、命令→队列→状态机→统计六阶段、比较辅助、头依赖和成本；D23代码为反馈后通过，比较函数为教师提供，移出assert两处为授权教师代改，不记独立。共享report口问未答。

待完成：A01正式清单审查与独立诊断；A02增量接收的完整合法/分段/逐字节/超长/截断超时/校验错误/连续帧恢复；A03队满拒绝的可观测计数。本日只推进A03计数及A02文本分帧子集，不能据此宣称完整G0通过。项目L13二进制协议冻结尚未进行，本课不提前冻结该协议。

当前滚动台账没有已确认的L6结束窗口，D23有效净分钟未知、正式关口仍有差额，不能由日期或D号判为实际L6末或30小时完成。周复习与周总结在确认实际L末时补齐，不取消。板端及Python/C++/Linux余额、周30小时与总900小时保留；Git行政不计学生学习。

本次先补已接通的提交→队列接口的满拒计数，再把新增分帧接到该提交接口，教学依赖由既有接口契约走向新的输入来源。A01–A03是正式验收编号，不代表必须按编号分别授完；本次不改变L6模块集成顺序，也不把L13二进制协议提前当作已授。

**当天300分钟安排**

| 单元 | 分钟 | 新增/深化及交付 | 预算归类 |
|---|---:|---|---|
| D23主动回忆 | 25 | 共享report、返回状态和断言副作用，一道短诊断 | 测试复盘25 |
| 队满拒绝的计数契约 | 35 | 区分一次提交、拒绝原因与一次计数，不重复入队 | 主线35 |
| counted适配新核心 | 45 | 学生只写新适配器，复用submit_command；拒绝保持及混合请求验收 | 主线45 |
| 增量接收首讲 | 45 | 块边界不是帧边界；调用者持有上下文，最小例预测 | 主线15、基础30 |
| 单字符分帧新核心 | 65 | 普通累积/换行完成/输出有效性，分35+30分钟 | 主线65 |
| 超长恢复与联动诊断 | 55 | 丢弃到边界、连续帧与两实例；首错定位、字节处理成本 | 主线20、工具25、算法10 |
| G0差额与主动复盘 | 30 | 一条完整输入链路及尚未验项；延迟迁移计划 | 算法10、测试复盘20 |

合计300分钟：主线180、工具25、算法20、基础30、测试复盘45。归类互斥，表中均为备课容量，实际按采时登记。45–60分钟之间安排短休息，65分钟段拆开，休息、教师处理及工具等待另计。卡点用局部例补强，调整后说明剩余安排；扩展只替换尚未使用容量。

**开场只问一题，先等回答**

A、B都处于RUN，outA与outB指向同一个shared。A先用{10,20}调用collect_samples并写入outA，B再用{100,200}调用collect_samples并写入outB。此后A通过outA再读average，是多少，为什么？保留D23原未答断点，先等学生作答；不另换题，也不要求重写旧函数。答后用一处已有调用检查为何操作要放在assert之外，不展开同义复问。

**新增一：失败可观测，但不能重复执行操作**

submit_command已负责分类与入队。新的submit_counted只适配“每次队满拒绝记一次”，不是再写分类器，也不是再调用queue_push。它返回原提交结果；只在SUBMIT_FULL时增加counts->full_rejections，成功和无效命令不增加。有效指针、合法队列状态；本课计数从0开始，调用总数不超过20，不涉及计数溢出。计数属于调用者指定对象，两设备要分开记就提供两个对象。

接口与新类型见下方完整头文件。学生核心文件已创建为空：

D:/Apostgraduate/opencode/embed-study/03-code_codex/D24-command-stream/D24-submit-counted.c

包含D24-command-stream.h。只写新接口函数体，原有函数由教师链接，不复制旧实现。验收：空队提交RUN成功且计数0；满队提交RUN/STOP分别返回FULL、各增加1，队列各字段与槽位保持；满队提交RUNx仍先判INVALID，不增加满拒数；NULL文本为INVALID且不增数；出队腾空后再提交成功，不误增。失败源与原断言保留，修后按同一验收重跑。submit_counted目标尚未实现、尚未运行。

| 返回 | 数值 | 产生条件 | 可以依赖的输出 |
|---|---:|---|---|
| SUBMIT_OK | 0 | RUN或STOP成功入队 | 队列新增一个对应事件，设备状态尚不改变，计数保持 |
| SUBMIT_INVALID | 1 | NULL、未知或空命令 | 队列、计数保持；即使队满也归此原因 |
| SUBMIT_FULL | 2 | 合法命令遇满队 | 队列保持，满拒计数增加1 |

**新增二：增量与持久上下文**

一条RUN加换行可能分两次到达：第一块只有RU，第二块是N加换行。读取块结束仅表示暂时没新字节，不能判定收到完整命令，也不能清掉已收RU。增量接收是每次只处理本次收到的字节，把尚未成帧的状态留在调用者持有的LineParser对象中，下次接着用。函数内自动局部对象每次重新初始化不能承担这个跨调用状态；两个解析实例用两个对象，禁止共享全局累积缓冲。

先带读已验证的D24-stream-context-demo.c。observe只记录调用次数与末字符，不实现分帧目标。第一块执行两次后calls=2、last='U'；第二块再执行两次后calls=4、last为换行。参数复制的是指针值，写入的是同一个context对象。改变分块方式不会改变输入字节的先后次序。演示通过不等于line_feed完成。

```c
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

```

本课PC文本分帧v0约定：输入为ASCII可打印字符或LF（'\n'），每行1–4个载荷字符，LF结束一帧；输出字符串要补'\0'，所以存储5格。这里LF与字符串结束符不同，LF从输入到达，'\0'由程序写进输出。CR不作自动规范化，本课正式验收不输入CR或二进制零字节，后续协议需另定。RUN/STOP的业务合法性由旧分类器判断，分帧层也可能交出GO这样的完整但未知命令。

LineParser由调用者以{0}初始化。length为目前保留的载荷数量，范围0..4；dropping为0表示普通收集，1表示本帧已超长、正在丢弃直到LF。text保存已收字符，只有输出READY时out才是新完整字符串，不能把内部尚未终止的数组当字符串读。丢弃状态可能还留旧字符，不能将其当新帧。所有指针有效，out有至少5格，out与parser.text不重叠。

学生空白核心：

D:/Apostgraduate/opencode/embed-study/03-code_codex/D24-command-stream/D24-line-feed.c

接口每次输入一个字符，最多产生一个帧结果；不等后续输入，不循环等待，不读取串口或stdin。单次状态规则：

| 结果 | 数值 | 条件 | 输出与后续状态 |
|---|---:|---|---|
| LINE_WAIT | 0 | 当前帧未遇LF，包括超长后丢弃期间 | out保持，parser保留必要上下文 |
| LINE_READY | 1 | LF到达且普通模式已有1..4字符 | out写完整本帧载荷与'\0'，本帧完成并恢复初始收集状态 |
| LINE_REJECTED | 2 | LF到达且本帧为空，或已进入超长丢弃状态 | out保持，不提交命令，本帧结束并恢复初始收集状态 |

普通模式已收4字符后再来第5个非LF字符，进入dropping=1，返回WAIT；到LF才拒绝一次，不能按后续每个字符累计多个帧错误。若第5次输入就是LF，4字符帧仍合法。空LF拒绝。帧完成后length归0、dropping归0，不要求清零整个旧缓冲；后续只可读本轮有效范围。

先手走RU / N+LF的四次调用，不给出line_feed实现。理解确认后才写核心。验收：RUN+LF恰产生一次READY，先前out保持；STOP+LF四字符载荷有效；空LF一次REJECTED；RUNxx+LF整体一次REJECTED，随后STOP+LF能恢复；RUN+LF+STOP+LF连续输入得到两个READY；按每字节/不同分块喂同一字节序列结果一致；A收RU与B收ST交错后各自完成RUN/STOP，不能串帧。每次操作先执行、后assert。教师准备测试入口并代跑机械样本，不替学生写新增核心。

**完整新头文件（教师支架）**

来源：03-code_codex/D24-command-stream/D24-command-stream.h。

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

**联动与诊断**

调用者只在LINE_READY时调用submit_counted；LINE_WAIT不得读out提交，LINE_REJECTED不得把旧out再当新命令。用out初值STOP、输入RU尚未完整的案例，检查若错误提前提交会在哪次调用首次改变队列。再测满队RUN与满队RUNx，区分“完整帧”“合法命令”“成功入队”三个条件。队满策略本课仍拒绝且计数，禁止覆盖未消费项。设备状态只由消费阶段更新，不在解析阶段改变。

教师用临时错误副本植入“每次调用重置length”或“超长后立刻当新帧”，先由学生选能揭错的分段输入、预期结果与首次偏离点，按原验收修复复验。每字节有界处理，m个输入字符总O(m)；固定5格缓冲与几个标量为O(1)额外空间。若调用者另外保留全部历史帧，额外空间要按保存数量计算，不能算进解析器的固定空间结论。

**同主题扩展**

主任务提前完成时，用两台设备各自LineParser、队列和满拒计数交错喂入；一台超长恢复不影响另一台。再要求学生设计相同最终队列数量却具有不同满拒次数的两段历史，以验证仅看count会漏掉错误。扩展只用当前300分钟剩余容量，不增加其他语言或重复重抄旧函数。

**G0验收与收口**

本日如通过，最多分别记A03满拒计数子项及A02文本分帧/超长/连续帧子项的实际证据。A02截断后的超时、校验错误等未教未测，二进制协议仍依L13冻结；不改变正式A02标准、不用“本课文本没有校验”取消错校验验收。A01清单审查、学生独立错误定位及延迟迁移继续分别登记。新函数未写前不记通过，教师演示与预检不记学生独立。若需要后续完善接口，在开课按既定知识顺序说明新增能力，不提前宣称阶段结束。

D18/D19/D20既有窗口分别保留11月28日–12月2日、11月29日–12月3日、11月30日–12月4日；D21为12月1–5日，D22为12月3–7日，D23为12月4–8日。旧题选真实薄弱点短迁移，日复习与延迟独立复测分别留证；D24新知识在实际学习日后5–9天安排，不预填未来实测日期或分钟。

**新核心所依赖的已有定义原文**

以下为备课时磁盘实文。实际发题的同一条课堂正文必须贴出所需定义，发题前再次核对；不能只把学生指向文件。line_feed无旧自定义函数依赖；submit_counted复用submit_command，其调用的分类与入队依赖如下。旧函数不要求学生重抄。

来源：03-code_codex/D21-queue-device/D19-ring-queue.h

```c
#ifndef D19_RING_QUEUE_H
#define D19_RING_QUEUE_H

enum { QUEUE_CAPACITY = 3 };
enum QueueResult { QUEUE_OK, QUEUE_FULL, QUEUE_EMPTY };

struct IntQueue {
    int slots[QUEUE_CAPACITY];
    unsigned int head;
    unsigned int tail;
    unsigned int count;
};

enum QueueResult queue_push(struct IntQueue *q, int value);
enum QueueResult queue_pop(struct IntQueue *q, int *out);

#endif

```

来源：03-code_codex/D21-queue-device/D20-device-state.h

```c
#ifndef D20_DEVICE_STATE_H
#define D20_DEVICE_STATE_H
enum DeviceState { BOOT, IDLE, RUN, SAFE };
enum DeviceEvent { READY, START, STOP, FAULT, RESET };
enum DeviceState device_step(enum DeviceState current, enum DeviceEvent event);
#endif
```

来源：03-code_codex/D22-command-pipeline/submit-command.h

```c
#ifndef D22_SUBMIT_COMMAND_H
#define D22_SUBMIT_COMMAND_H

#include "../shared-command/d12-command-kind.h"
#include "../D21-queue-device/D19-ring-queue.h"
#include "../D21-queue-device/D20-device-state.h"

enum SubmitResult { SUBMIT_OK, SUBMIT_INVALID, SUBMIT_FULL };
enum SubmitResult submit_command(struct IntQueue *q, const char *text);

#endif

```

来源：03-code_codex/D22-command-pipeline/submit-command.c

```c
#include "submit-command.h"

enum SubmitResult submit_command(struct IntQueue *q, const char *text){
    int a = command_kind(text);
    if (a == -1 || a == 0)
    {
        return SUBMIT_INVALID;
    }else{
        if (q ->count == QUEUE_CAPACITY)
        {
            return SUBMIT_FULL;
        }else if (a == 1)
        {
            queue_push(q,START);
        }else if (a ==2)
        {
            queue_push(q,STOP);
        }
        return SUBMIT_OK;
    }
    
}
```

来源：03-code_codex/shared-command/d12-command-kind.c

```c
#include <string.h>

int command_kind(const char *command){
    if (command == NULL)
    {
        return -1;
    }
    else if (strcmp(command,"STOP") == 0){
        return 2;
    }
    else if (strcmp(command,"RUN") == 0)
    {
        return 1;
    }else return 0;
}
```

来源：03-code_codex/D21-queue-device/D19-ring-queue.c

```c
#include "D19-ring-queue.h"

enum QueueResult queue_push(struct IntQueue *q, int value){
    if (q->count < QUEUE_CAPACITY)
    {
        q->slots[q->tail] = value;
        q->tail = (q->tail + 1) % 3 ;
        q->count ++ ;
        return QUEUE_OK;
    }
    return QUEUE_FULL ;
}

enum QueueResult queue_pop(struct IntQueue *q, int *out){
    if (q->count == 0)
    {
        return QUEUE_EMPTY;
    }else {
        *out = q->slots[q->head];
        q->head = (q->head + 1) % 3 ;
        q->count -- ;
        return QUEUE_OK;
    }
    
}
```

来源：03-code_codex/D22-statistics/sample-stats.h

```c
#ifndef D22_SAMPLE_STATS_H
#define D22_SAMPLE_STATS_H
struct SampleStats {
    int valid_count;
    int invalid_count;
    int sum;
    float average;
};
struct SampleStats summarize_samples(const int samples[], int count);
#endif

```

来源：03-code_codex/D22-statistics/collect-samples.h

```c
#ifndef D22_COLLECT_SAMPLES_H
#define D22_COLLECT_SAMPLES_H
#include "sample-stats.h"
#include "../D21-queue-device/D20-device-state.h"
enum CollectResult { COLLECT_OK, COLLECT_NO_DATA, COLLECT_INACTIVE };
enum CollectResult collect_samples(enum DeviceState state,
                                   const int samples[], int count,
                                   struct SampleStats *out);
#endif

```

来源：03-code_codex/D22-statistics/collect-samples.c

```c
#include "collect-samples.h"

enum CollectResult collect_samples(enum DeviceState state, const int samples[],int count, struct SampleStats *out){
    struct SampleStats receive = {0};
    if (state != RUN){
        return COLLECT_INACTIVE;
    }else if (count <= 0)
    {
        *out = receive;
        return COLLECT_NO_DATA;
    }else {
        receive = summarize_samples(samples,count);
        *out = receive;
        if (receive.valid_count == 0)
        {
            return COLLECT_NO_DATA;
        }
        return COLLECT_OK;
    }
}
```

来源：03-code_codex/D22-statistics/sample-stats.c

```c
#include "sample-stats.h"

/* Teacher extraction from D2 reference-d2-statistics.c.
   Reuses the student's fault rule and accumulation; returns fields to caller. */
int is_fault(int value)
{
    if (value == -999)
    {
        return 1;
    }else return 0;
}

struct SampleStats summarize_samples(const int samples[], int count)
{
    struct SampleStats result = {0};
    for (int i = 0; i < count; i++)
    {
        if (is_fault(samples[i]) == 1)
        {
            result.invalid_count++;
        }else {
            result.sum += samples[i];
            result.valid_count++;
            result.average = (float) result.sum / result.valid_count;
        }
    }
    return result;
}

```

**教师最小例预检**

真实验证回执：03-code_codex/D24-command-stream/D24-preflight.json。严格C11编译退出0；运行退出0。预检仅覆盖跨调用上下文演示和新头文件可编译，两个学生核心仍为0字节，未运行目标功能验收。
