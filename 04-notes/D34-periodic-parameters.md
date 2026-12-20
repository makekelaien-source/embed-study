# D34｜从固定脉宽到双通道参数设计

下一实际学习日教案，尚未授课。三月双轴平台准备期，回到 L8 非阻塞周期调度和双路 PWM（pulse width modulation，脉宽调制）。D30 留下的核心保留。D33 Linux 工具已涉及解释器与依赖，衔接复习后连续 C，不把工具课当作 C 课时。月日不预填，先采时，查最新断点与长期教师纠错表，展示当周及本日预算。

## 300 分钟安排

| 分钟 | 内容与交付 |
|---:|---|
| 25 | D33 主动回忆。独立诊断启动入口与数据文件，给一条依据，管道复测到期则合并，不重复计时。 |
| 35 | C 前置短迁移。用已有按键原码检查一次边沿和消抖重计时，按先前位图复核输出掩码。保留没测的板端集成。 |
| 45 | 周期回绕与晚检查。带读下方四步短例，学生选一个能暴露错误的时间点并解释一次无符号回绕。 |
| 50 | 配置与运行状态。拆分通道周期、两档宽度、最近更新时间与当前档位，给出两个不同通道的初态表。 |
| 55 | 学生实现一个按参数更新通道的新核心。旧计时、选档和读宽度函数由教师接入，不重抄。 |
| 50 | 教师提供双通道调用支架，学生预测同时到期与迟到的结果，选一组会暴露通道互相污染的输入。 |
| 40 | 回归、诊断与复盘。检查原九轮和新增边界，学生解释一条首个有效失败，列出以后测波形需要的证据。 |

主线 180、算法 25、基础 40、测试复盘 55、工具 0 分钟。休息另计。复习后不在系统之间往返。全周 Python、Linux 专项余额与 L8 评估按台账保留。

## 开场只问一题

假设 /home/box/robot/ 下有 run.py 和 mode.txt（AUTO），/home/box/mode.txt 存在且为 MANUAL。当前目录 /home/box，两份文件都可读，/usr/bin/python3 有效。run.py 复用 D33-read-mode.py 的完整正文，教师已在等价目录验证。课堂贴全脚本和命令。

```python
with open("mode.txt", "r") as f:
    print(f.read())
```

```bash
/usr/bin/python3 /home/box/robot/run.py
```

明确问 run.py 第一行 open("mode.txt", "r") 读取哪份配置文件，请给完整路径和理由。按回答局部补强。12 月 24–28 日另外留证多段非零管道与空报告有效性，避免重复要求重写命令。虚拟环境激活操作未授。

## C 带读与实际依赖

先用独立秒表解释。上次更新时间 100 毫秒，周期 10 毫秒，程序在 113 毫秒才检查。现有策略以实际检查时刻为下次起点，超过多周期也只更新一次。保持节奏的另一策略需要不同的基准推进规则，不能混用本题验收。传入对象指针必须有效，周期为正，两次所比较时刻真实跨度小于一个 32 位计数周期。相减按无符号宽度回绕。返回 0 表示未到，保持状态；1 表示本次到期，最近时间改成 now_ms。教学对照，109 保持、113 更新、120 保持、123 更新。先给初态再预测。来源为 D30 学习册 03-code_codex 同名文件，以下为实际代码。教师在开课时从原册恢复到新的练习目录，无覆盖。课堂按题贴齐本次依赖。

### D30-periodic-types.h

```c
#ifndef D30_PERIODIC_TYPES_H
#define D30_PERIODIC_TYPES_H

#include <stdint.h>

/* Teacher-provided types; student implements periodic_take in the .c file. */
struct periodic_job {
    uint32_t last_ms;
    uint32_t period_ms;
};

int periodic_take(struct periodic_job *job, uint32_t now_ms);

#endif
```

### D30-periodic-take.c

```c
#include "D30-periodic-types.h"

int periodic_take(struct periodic_job *job, uint32_t now_ms){
    if (now_ms - job->last_ms >= job->period_ms)
    {
        job->last_ms = now_ms;
        return 1;
    }
    return 0;
}/*周期到了，更新last*/
```

### D30-pulse-channel.h

```c
#ifndef D30_PULSE_CHANNEL_H
#define D30_PULSE_CHANNEL_H

#include "D30-periodic-types.h"

enum pulse_phase {
    PULSE_FIRST = 0,
    PULSE_SECOND = 1
};

struct pulse_channel {
    struct periodic_job timer;
    uint32_t width_us[2];
    enum pulse_phase phase;
};

/* Caller supplies a valid object with phase FIRST or SECOND. Units: microseconds. */
uint32_t pulse_channel_width(const struct pulse_channel *channel);

/* Valid input: PULSE_FIRST or PULSE_SECOND. Returns the other phase. */
enum pulse_phase pulse_phase_next(enum pulse_phase phase);

#endif
```

### D30-pulse-channel-width.c

```c
/* Teacher reference, provided after the student explicitly requested the implementation. */
#include "D30-pulse-channel.h"

uint32_t pulse_channel_width(const struct pulse_channel *channel)
{
    return channel->width_us[channel->phase];
}
```

### D30-pulse-phase-next.c

```c
/* Teacher reference explicitly requested by the student; C11 enum arithmetic. */
#include "D30-pulse-channel.h"

enum pulse_phase pulse_phase_next(enum pulse_phase phase)
{
    return 1 - phase;
}
```

### D30-pwm-app.h

```c
#ifndef D30_PWM_APP_H
#define D30_PWM_APP_H

#include "D30-periodic-types.h"

/* Both arrays have exactly two initialized elements; no invalid-argument cases. */
void pwm_app_step(struct periodic_job jobs[2], uint32_t pulses_us[2], uint32_t now_ms);

#endif
```

### D30-pwm-app-step.c

```c
#include "D30-pwm-app.h"

void pwm_app_step(
struct periodic_job jobs[2],
uint32_t pulses_us[2],uint32_t now_ms){
    int a = periodic_take(&jobs[0],now_ms);
    int b = periodic_take(&jobs[1],now_ms);
    if (a == 1)
    {
        if (pulses_us [0] == 1000)
        {
            pulses_us[0] = 1500;
        }
        else if (pulses_us [0] == 1500)
        {
            pulses_us[0] = 1000;
        }
    }
    if (b == 1)
    {
        if (pulses_us [1]== 1750)
        {
            pulses_us[1] = 1250;
        }
        else if (pulses_us [1]== 1250)
        {
            pulses_us[1] = 1750;
        }
    }
}
```

### D34-periodic-demo.c

```c
#include "D30-periodic-types.h"
#include <stdio.h>
#include <inttypes.h>

int main(void)
{
    struct periodic_job job = {100u, 10u};
    uint32_t samples[] = {109u, 113u, 120u, 123u};
    for (unsigned i = 0; i < 4; ++i) {
        int due = periodic_take(&job, samples[i]);
        printf("%" PRIu32 " %d %" PRIu32 "\n", samples[i], due, job.last_ms);
    }
    return 0;
}
```

## 学生新增核心与验收

先用单通道走一遍旧函数关系。timer.period_ms 和 width_us 两项是预设参数。timer.last_ms 和 phase 随时间变化。数组索引 0、1 只表示两个有效档位，不能把 0 误当作关闭。PULSE_FIRST 表示当前选择数组第 0 项，PULSE_SECOND 对应第 1 项。已有选择与切档函数为 D30 应学生要求提供的参考。调用者只传有效对象、有效档位与正周期。所有示例均是电脑模拟，不据此操作舵机。

布置前先在 03-code_codex 建新空白源文件并给完整路径。接口为 void pulse_channel_step(struct pulse_channel *channel, uint32_t now_ms)。只写新增合并逻辑。未到时各字段不变；到期只切换一次，记录实到时刻；两种情况均可读取本通道当前宽度，另一通道状态及所有配置不变。禁止按脉宽值猜档位。由教师按依赖构建入口验证，学生不重写旧函数。

| 初始状态及连续调用 | 预期观察 |
|---|---|
| A 最近 0、周期 500、两档 1000/1500 微秒、第一档。B 最近 0、周期 750、两档 1750/1250、第一档 | 499 时均保持，500 时仅 A 切换，750 时仅 B 切换，1000 时仅 A 切换，1500 时同时切换到 1500/1750。原九轮全验。 |
| 承接 1500，直接检查 2400、2401 | 2400 各切换一次，最近时间均为 2400。2401 保持。 |
| 单独重置，最近 4294967291、周期 10、两档 1300/1300、第一档；先传 4 再传 5 | 4 时差 9，5 时差 10。后一次切为第二档，宽度仍为 1300，须直接观察档位。 |

同主题提前扩展：比较迟到时以实际检查时刻重排与维持原相位两种策略的时间序列，先说明跳过和追赶的区别再迁移。硬件新操作前核对实物、旧镜像和恢复路径。波形、引脚、舵机角度与系统精度仍未测。教师预检仅含旧核心和四步示例，见 D34-periodic-preflight.json，学生新增目标尚未实现。
