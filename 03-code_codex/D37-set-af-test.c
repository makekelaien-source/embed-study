#include <stdint.h>
#include <stdio.h>
void set_af(uint32_t afr[], unsigned pin, unsigned af);
int main(void) {
    const uint32_t cases[][4] = {
        {7,2,0x22000000u,0xFFFFFFFFu},
        {9,2,0x72000000u,0xFFFFFF2Fu},
        {13,1,0x72000000u,0xFF1FFFFFu},
        {8,0,0x72000000u,0xFFFFFFF0u}
    };
    unsigned failed=0;
    for(unsigned i=0;i<4;i++){
        uint32_t regs[2]={0x72000000u,0xFFFFFFFFu};
        set_af(regs,cases[i][0],cases[i][1]);
        int ok=regs[0]==cases[i][2] && regs[1]==cases[i][3];
        printf("%lu %lu %08lX %08lX %s\n",(unsigned long)cases[i][0],
               (unsigned long)cases[i][1],(unsigned long)regs[0],
               (unsigned long)regs[1],ok?"PASS":"FAIL");
        if(!ok) ++failed;
    }
    return failed!=0;
}
