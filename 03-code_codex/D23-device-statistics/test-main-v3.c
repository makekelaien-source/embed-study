#include <assert.h>
#include "submit-command.h"
#include "queue-device-all.h"
#include "collect-samples.h"

int main(void){
    struct IntQueue q = {0}; enum DeviceState state = IDLE;
    int values []= {20,-999,30}; struct SampleStats report = {7,8,9,10.0f};
    struct SampleStats *d = &report;
    /*submit_command判断是否为STOP/RUN*/
    /*queue_push写入value队列*/ /*queue_pop*out取出*/
    /*device_step状态机核对，第一个状态，第二个时间*/
    /*device_consume_all持续取出队列 */
    /*summarize_samples 计算平均数，返回最后计算结果*/
    /*collect_samples 导出计算结果与否*/
    /*step 1*/
    enum CollectResult c = collect_samples(state,values,sizeof values / sizeof values[0] values,d);
    assert(q.count == 0);assert(state == IDLE);assert(c == COLLECT_INACTIVE);assert(d == &report);
    /*step 2*/
    submit_command(&q,"RUN");
    c = collect_samples(state,values,sizeof values / sizeof values[0],d);
    assert(q.count == 1);assert(state == IDLE);assert(c == COLLECT_INACTIVE);assert(d == &report);
    /*step 3*/
    device_consume_all(&q,&state);
    const struct SampleStats e = report;
    c = collect_samples(state,values,sizeof values / sizeof values[0],d);
    assert(q.count == 0); assert(state == RUN);
    assert(c == COLLECT_OK); 
    assert(d->average == e.average);
    assert(d->invalid_count == e.invalid_count);
    assert(d->sum== e.sum);assert(d->valid_count == e.valid_count)
}