#include "frame.h"

void finish_round(unsigned current, unsigned elapsed, 
                Sample a,Sample b, Report *out){
    if (elapsed <6)
    {
        if ( a.round == current &&a.round == b.round )
        {
            out->accepted ++;
            out->a = a.value;
            out->b = b.value;
            return;
        }
    }
    out->faults ++;
}