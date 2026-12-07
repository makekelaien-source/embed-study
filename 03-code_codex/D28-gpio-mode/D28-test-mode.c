/* Teacher contract checks. Student implementation is linked separately. */
#include <stdint.h>
#include <stdio.h>
#include <limits.h>
#include <inttypes.h>
uint32_t gpio_set_mode(uint32_t old_moder, unsigned int pin, unsigned int mode);
int main(void)
{
    unsigned int cases = 0u;
    const struct { uint32_t old; unsigned int pin, mode; uint32_t want; } fixed[] = {
        {0u,3u,1u,0x40u}, {0xFFu,3u,1u,0x7Fu},
        {0xFFu,3u,0u,0x3Fu}, {0u,15u,3u,0xC0000000u},
        {0xFFu,16u,1u,0xFFu}, {0xFFu,3u,4u,0xFFu}
    };
    for (unsigned int i=0u; i<sizeof fixed/sizeof fixed[0]; ++i) {
        uint32_t got=gpio_set_mode(fixed[i].old,fixed[i].pin,fixed[i].mode);
        ++cases;
        if(got!=fixed[i].want) {
            fprintf(stderr,"FIXED_FAIL i=%u old=%08" PRIx32 " pin=%u mode=%u got=%08" PRIx32 " want=%08" PRIx32 "\n",i,fixed[i].old,fixed[i].pin,fixed[i].mode,got,fixed[i].want);
            return 1;
        }
    }
    const uint32_t backgrounds[]={0u,UINT32_MAX,0xA5A5A5A5u,0x5A5A5A5Au,0x01234567u,0x89ABCDEFu,0x80000000u,1u};
    for(unsigned int i=0u;i<sizeof backgrounds/sizeof backgrounds[0];++i) {
        uint32_t old=backgrounds[i];
        for(unsigned int pin=0u;pin<16u;++pin) {
            uint32_t mask=UINT32_C(3)<<(2u*pin);
            for(unsigned int mode=0u;mode<4u;++mode) {
                uint32_t got=gpio_set_mode(old,pin,mode);
                ++cases;
                if(((got>>(2u*pin))&3u)!=mode || (got&~mask)!=(old&~mask)) {
                    fprintf(stderr,"FIELD_OR_PRESERVE_FAIL background=%u pin=%u mode=%u\n",i,pin,mode);
                    return 1;
                }
            }
        }
        const unsigned int pins[]={16u,UINT_MAX,0u,15u};
        const unsigned int modes[]={0u,1u,4u,UINT_MAX};
        for(unsigned int j=0u;j<4u;++j) {
            ++cases;
            if(gpio_set_mode(old,pins[j],modes[j])!=old) {
                fprintf(stderr,"INVALID_KEEP_FAIL background=%u case=%u\n",i,j);
                return 1;
            }
        }
    }
    printf("GPIO_MODE_CHECKS=PASS cases=%u\n",cases);
    return 0;
}
