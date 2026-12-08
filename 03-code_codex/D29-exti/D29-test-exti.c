#include <stdio.h>
#include "exti_demo.h"
int main(void)
{
    const unsigned int input_pr[]={0u,8u,9u,8u,1u};
    const unsigned int expected_pr[]={0u,8u,8u,8u,0u};
    const unsigned int expected_count[]={0u,0u,1u,1u,2u};
    int bad=0;
    simulated_pr=0u;
    exti0_count=0u;
    for(unsigned int i=0;i<5;++i){
        simulated_pr=input_pr[i];
        EXTI0_IRQHandler();
        unsigned int count=exti0_count;
        int ok=simulated_pr==expected_pr[i] && count==expected_count[i];
        printf("call=%u pr_before=%u pr_after=%u count=%u expected_pr=%u expected_count=%u %s\n",i+1u,input_pr[i],simulated_pr,count,expected_pr[i],expected_count[i],ok?"PASS":"FAIL");
        if(!ok)++bad;
    }
    printf("FAILED_ROWS=%d TOTAL_ROWS=5\n",bad);
    return bad?1:0;
}
