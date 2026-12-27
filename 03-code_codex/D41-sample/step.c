#include "machine.h"

Action sample_step(Sampler *s, uint32_t now_ms, 
                    int request, int ready){
    if (s->state == IDLE )
    {
        if (request == 0){
            return NONE;}
        s->since_ms = now_ms;
        s->state = WAITING;
        return START;
    }else if (s->state == WAITING)
    {
        int a = decide_sample(s->since_ms, now_ms, ready);
        if (a == WAIT)
        {
            return NONE;
        }else if (a == READ)
        {
            s->state = IDLE;
            return PUBLISH;
        }else if (a == TIMEOUT)
        {
            s->state = RECOVERING;
            s->since_ms = now_ms;
            return NONE;
        }    
    }else if (s->state == RECOVERING)
    {
        int b = decide_recovery(s->since_ms, now_ms, ready);
        if (b == PENDING)
        {
            return NONE;
        }else if (b == DRAIN)
        {
            s->state = IDLE;
            return DISCARD;
        }else if (b == EXPIRED)
        {
            s->state = FAULT;
            return NONE;
        }    
    }else if (s->state == FAULT)
    {
        return NONE;
    }
return NONE ;
}