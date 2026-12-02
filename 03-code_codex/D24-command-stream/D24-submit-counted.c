#include "D24-command-stream.h"

enum SubmitResult submit_counted(struct IntQueue *q, const char *text, struct SubmitCounts *counts){
    int result = submit_command(q,text);
    if (result == SUBMIT_FULL)
    {
        counts->full_rejections ++;
    }
    else if (result ==SUBMIT_OK)
    {
    }else if (result == SUBMIT_INVALID)
    {
    }
    return result ; 
}/*实现底层架构：单次调用，先识别FULL，然后识别RUN\STOP，最后识别NULL*/