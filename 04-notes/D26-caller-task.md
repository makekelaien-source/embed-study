# D26｜调用端实现任务

学生只写D26-collect-and-print.c中的collect_and_print，不重抄旧函数或写main。
接口见D26-caller.h。包含D26-caller.h、stdio.h后调用既有collect_samples恰好一次，按四种状态显示一行并返回采样函数原返回值。不得自行修改report或samples。

状态契约：OK=0，RUN参数合法且至少一有效样本，报告为本批结果，显示OK valid=%d invalid=%d sum=%d average=%.1f\n；NO_DATA=1，RUN参数合法且空批/全无效，显示NO_DATA valid=%d invalid=%d\n，不展示占位均值；INACTIVE=2，参数合法非RUN，只显示INACTIVE\n，旧报告不能当本批结果；BAD_ARGUMENT=3，reportNULL/count负数/samplesNULL配正数量，优先设备状态，只显示BAD_ARGUMENT\n，不读输出。非NULL指针有效范围、有效state由调用者保证。BAD_ARGUMENT不是C错误码，是本接口枚举。

验收：12种首调用各接一次RUN混合批，检查返回值/四字段/输入保持/精确输出。混合42,-999,18得到OK valid=2 invalid=1 sum=60 average=30.0；NULL/0空批显示NO_DATA valid=0 invalid=0；-999,-999显示NO_DATA valid=0 invalid=2；BOOT/IDLE/SAFE合法输入显示INACTIVE且保留旧报告；NULL/2、负数量、输出NULL显示BAD_ARGUMENT，IDLE+NULL/2也优先BAD_ARGUMENT；有效样本0显示OK及实测0均值。每行末尾换行。每次初始旧报告2/1/30/15；教师测试批跑。返回业务状态与main进程退出状态分开。

准备验证：恢复D25五份原始字节，首次漏-I导致头文件找不到，失败回执D26-restored-validation.json保留；补构建参数后D26-restored-validation-v1.json严格C11 build0/run0原16例全过。D26-teacher-check.py --preflight只编译测试入口通过，不代表空白学生核心通过。

## 实际已有依赖（教师准备，学生不抄）

### 03-code_codex/D21-queue-device/D20-device-state.h

```c
#ifndef D20_DEVICE_STATE_H
#define D20_DEVICE_STATE_H
enum DeviceState { BOOT, IDLE, RUN, SAFE };
enum DeviceEvent { READY, START, STOP, FAULT, RESET };
enum DeviceState device_step(enum DeviceState current, enum DeviceEvent event);
#endif
```

### 03-code_codex/D22-statistics/sample-stats.h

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

### 03-code_codex/D22-statistics/sample-stats.c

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

### 03-code_codex/D26-caller-integration/D25-collect-checked.h

```c
#ifndef D25_COLLECT_CHECKED_H
#define D25_COLLECT_CHECKED_H
#include "../D22-statistics/sample-stats.h"
#include "../D21-queue-device/D20-device-state.h"
enum CollectResult { COLLECT_OK, COLLECT_NO_DATA, COLLECT_INACTIVE, COLLECT_BAD_ARGUMENT };
enum CollectResult collect_samples(enum DeviceState state,
                                  const int samples[], int count,
                                  struct SampleStats *out);
#endif

```

### 03-code_codex/D26-caller-integration/D25-collect-checked.c

```c
#include "D25-collect-checked.h"
#include <stddef.h>

enum CollectResult collect_samples(enum DeviceState state, const int samples[],int count, struct SampleStats *out){
    struct SampleStats receive = {0};
    if (out == NULL || count < 0 )
    {
        return COLLECT_BAD_ARGUMENT;
    }else if (samples == NULL && count > 0)
    {
        return COLLECT_BAD_ARGUMENT;
    }
    
    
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

### 03-code_codex/D26-caller-integration/D26-caller.h

```c
#ifndef D26_CALLER_H
#define D26_CALLER_H
#include "D25-collect-checked.h"

enum CollectResult collect_and_print(enum DeviceState state,
                                    const int samples[], int count,
                                    struct SampleStats *report);
#endif

```
