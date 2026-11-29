#include <assert.h>
#include "submit-command.h"
#include "queue-device-all.h"
#include "collect-samples.h"
#include "stats-equal.h"

int main(void){
    struct IntQueue q = {0}; enum DeviceState state = IDLE;
    int values []= {20,-999,30}; struct SampleStats report = {7,8,9,10.0f};
    struct SampleStats *d = &report;
    struct SampleStats old = report;
    struct SampleStats verify = {2,1,50,25};
    /*submit_command判断是否为STOP/RUN*/
    /*queue_push写入value队列*/ /*queue_pop*out取出*/
    /*device_step状态机核对，第一个状态，第二个时间*/
    /*device_consume_all持续取出队列 */
    /*summarize_samples 计算平均数，返回最后计算结果*/
    /*collect_samples 导出计算结果与否*/
    /*step 1*/
    enum CollectResult c = collect_samples(state,values,sizeof values / sizeof values[0] ,d);
    assert(q.count == 0);assert(state == IDLE);assert(c == COLLECT_INACTIVE);assert(sample_stats_equal(old,report) == 1);
    /*step 2*/
    enum SubmitResult submit_result = submit_command(&q,"RUN");
    assert(submit_result == SUBMIT_OK);
    c = collect_samples(state,values,sizeof values / sizeof values[0],d);
    assert(q.count == 1);assert(state == IDLE);assert(c == COLLECT_INACTIVE);assert(sample_stats_equal(old,report) == 1);
    /*step 3*/
    enum QueueResult consume_result = device_consume_all(&q,&state);
    assert(consume_result == QUEUE_OK);
    c = collect_samples(state,values,sizeof values / sizeof values[0],d);
    assert(q.count == 0); assert(state == RUN);
    assert(c == COLLECT_OK); 
    assert(sample_stats_equal(*d,verify) == 1);
    /*step4*/
    int invalid[] = {-999, -999};
    struct SampleStats verift2= {0,2,0,0};
    int late[] = {100, 200};
    c = collect_samples(state,invalid,sizeof invalid / sizeof invalid[0] ,d);
    assert(q.count == 0);assert(state == RUN);assert(c == COLLECT_NO_DATA);assert(sample_stats_equal(*d,verift2) == 1);
    /*step 5*/
    struct SampleStats verify3 = {2,0,300,150};
    enum SubmitResult submit_result2 = submit_command(&q,"STOP");
    assert(submit_result2 == SUBMIT_OK);
    c = collect_samples(state,late,sizeof late / sizeof late[0] ,d);
    assert(q.count == 1);assert(state == RUN);assert(c == COLLECT_OK);assert(sample_stats_equal(*d,verify3) == 1);
    /*step6*/    
    enum QueueResult consume_result2 = device_consume_all(&q,&state);
    assert(consume_result2 == QUEUE_OK);
    c = collect_samples(state,values,sizeof values / sizeof values[0],d);
    assert(q.count == 0); assert(state == IDLE);
    assert(c == COLLECT_INACTIVE); 
    assert(sample_stats_equal(*d,verify3) == 1);
}
