#include "stm32f4xx.h"
#include "tusb.h"

uint32_t SystemCoreClock=16000000u;
static volatile uint32_t ms;
void SystemInit(void) {
    __disable_irq();
    SCB->VTOR=0x08004000;
    SysTick->CTRL=0;
    for(unsigned i=0;i<3;i++) NVIC->ICER[i]=NVIC->ICPR[i]=0xffffffff;
    RCC->CR |= RCC_CR_HSION;
    while(!(RCC->CR & RCC_CR_HSIRDY)) {}
    RCC->CFGR=0;
    while(RCC->CFGR & RCC_CFGR_SWS) {}
    RCC->CR &= ~RCC_CR_PLLON;
}
void __libc_init_array(void) {}
void SysTick_Handler(void) { ++ms; }
uint32_t tusb_time_millis_api(void) {return ms;}
void OTG_FS_IRQHandler(void) {tud_int_handler(0);}
static const tusb_desc_device_t dev={
 .bLength=18,.bDescriptorType=TUSB_DESC_DEVICE,.bcdUSB=0x0200,
 .bDeviceClass=0xef,.bDeviceSubClass=2,.bDeviceProtocol=1,.bMaxPacketSize0=64,
 .idVendor=0xcafe,.idProduct=0x4001,.bcdDevice=0x0100,.iManufacturer=1,
 .iProduct=2,.iSerialNumber=3,.bNumConfigurations=1
};
uint8_t const *tud_descriptor_device_cb(void){return (void*)&dev;}
static const uint8_t cfg[]={
 TUD_CONFIG_DESCRIPTOR(1,2,0,TUD_CONFIG_DESC_LEN+TUD_CDC_DESC_LEN,0,100),
 TUD_CDC_DESCRIPTOR(0,0,0x81,8,0x02,0x82,64)
};
uint8_t const *tud_descriptor_configuration_cb(uint8_t i){(void)i;return cfg;}
uint16_t const *tud_descriptor_string_cb(uint8_t i,uint16_t lang){
    (void)lang;
    static uint16_t s[32];
    static const char *const names[]={"","Lab","F401 Thermometer","ZBXTH401D41"};
    unsigned n=0;
    if(i==0) s[++n]=0x409;
    else if(i<4){while(names[i][n]){s[n+1]=names[i][n];n++;}}
    else return NULL;
    s[0]=0x0300+2*n+2;
    return s;
}
static bool usb;
static bool usb_init(void){
    RCC->CR |= RCC_CR_HSEON;
    uint32_t t=ms;
    while(!(RCC->CR & RCC_CR_HSERDY) || (RCC->CR & RCC_CR_PLLRDY))
        if(ms-t>100) return false;
    RCC->PLLCFGR=25u|(192u<<6)|(1u<<16)|RCC_PLLCFGR_PLLSRC_HSE|(4u<<24);
    RCC->CR |= RCC_CR_PLLON;
    while(!(RCC->CR & RCC_CR_PLLRDY)) if(ms-t>150) return false;
    // Keep the core on the board's 25 MHz crystal for stable 500 ms sampling.
    RCC->CFGR=RCC_CFGR_SW_HSE;
    while((RCC->CFGR & RCC_CFGR_SWS)!=RCC_CFGR_SWS_HSE)
        if(ms-t>200) return false;
    SystemCoreClock=25000000u;
    SysTick_Config(SystemCoreClock/1000u);
    USART2->CR1=0;
    USART2->BRR=(SystemCoreClock+4800u)/9600u;
    USART2->CR1=USART_CR1_UE|USART_CR1_TE;
    GPIOA->AFR[1]=(GPIOA->AFR[1]&~0xff000u)|0xaa000u;
    GPIOA->MODER=(GPIOA->MODER&~(15u<<22))|(10u<<22);
    GPIOA->OSPEEDR|=15u<<22;
    RCC->AHB2ENR|=RCC_AHB2ENR_OTGFSEN;
    (void)RCC->AHB2ENR;
    RCC->AHB2RSTR|=RCC_AHB2RSTR_OTGFSRST;
    RCC->AHB2RSTR&=~RCC_AHB2RSTR_OTGFSRST;
    USB_OTG_FS->GCCFG=USB_OTG_GCCFG_NOVBUSSENS|USB_OTG_GCCFG_PWRDWN;
    return tusb_init();
}
static void service(void){
    if(usb){tud_task();while(tud_cdc_available()) (void)tud_cdc_read_char();}
}
static void wait_ms(uint32_t n){uint32_t start=ms;while(ms-start<n) service();}
// Open-drain PB9 clock, PB8 data. 25 MHz HSE, 16 MHz fallback.
#define CLK (1u<<9)
#define DAT (1u<<8)
static void pause_bus(void){for(volatile unsigned i=0;i<12;i++) __NOP();}
static void line(unsigned pin,bool high){
    GPIOB->BSRR=high?pin:pin<<16;
    pause_bus();
}
static void stop(void){line(DAT,0);line(CLK,1);line(DAT,1);}
static unsigned pulse(void){
    line(CLK,1);
    unsigned bit=(GPIOB->IDR & DAT)!=0;
    line(CLK,0);
    return bit;
}
static bool send_byte(unsigned b){
    for(unsigned m=128;m;m>>=1){line(DAT,b&m);pulse();}
    line(DAT,1);return !pulse();
}
static bool start(unsigned b){
    line(DAT,1);line(CLK,1);
    if(!(GPIOB->IDR&DAT)){for(int i=0;i<9;i++)pulse();stop();}
    if((GPIOB->IDR&(CLK|DAT))!=(CLK|DAT))return false;
    line(DAT,0);line(CLK,0);return send_byte(b);
}
static uint8_t get_byte(bool last){
    unsigned b=0;line(DAT,1);
    for(unsigned i=0;i<8;i++) b=2*b+pulse();
    line(DAT,last);pulse();line(DAT,1);
    return b;
}
static uint8_t crc(const uint8_t *p,unsigned count){
    uint8_t c=255;
    while(count--){
        c^=*p++;
        for(int i=0;i<8;i++) c=(c<<1)^((c&128)?0x31:0);
    }
    return c;
}
static bool measure(uint8_t *p){
    for(unsigned a=0x88;a<=0x8a;a+=2){
        bool ok=start(a)&&send_byte(0x24)&&send_byte(0);
        stop();
        if(!ok)continue;
        wait_ms(20);
        if(start(a+1)){
            for(unsigned i=0;i<6;i++)p[i]=get_byte(i==5);
            stop();
            if(crc(p,2)==p[2]&&crc(p+3,2)==p[5])return true;
        }else stop();
    }
    return false;
}
volatile uint8_t latest[12] __attribute__((section(".sample")));
int main(void){
    RCC->AHB1ENR|=3;
    RCC->APB1ENR|=RCC_APB1ENR_USART2EN;
    GPIOB->BSRR=CLK|DAT;
    GPIOB->OTYPER|=CLK|DAT;
    GPIOB->PUPDR=(GPIOB->PUPDR&~0xf0000u)|0x50000u;
    GPIOB->MODER=(GPIOB->MODER&~0xf0000u)|0x50000u;
    GPIOA->AFR[0]=(GPIOA->AFR[0]&~0xf00u)|0x700u;
    GPIOA->MODER=(GPIOA->MODER&~0x30u)|0x20u;
    USART2->CR1=0;USART2->BRR=1667;USART2->CR1=USART_CR1_UE|USART_CR1_TE;
    SysTick_Config(16000);__enable_irq();
    usb=usb_init();
    wait_ms(30);
    uint32_t next=ms;
    unsigned seq=0;
    for(;;){
        while((int32_t)(ms-next)<0)service();
        next+=500;
        uint8_t p[12]={'T','H',1,0,0,0,0,0,0,0,0,0};
        ++seq;p[3]=seq;p[4]=seq>>8;
        if(!measure(p+5))p[2]=0;
        p[11]=crc(p,11);
        for(unsigned i=0;i<sizeof p;i++)latest[i]=p[i];
        if(usb&&tud_cdc_connected()&&tud_cdc_write_available()>=sizeof p){
            tud_cdc_write(p,sizeof p);tud_cdc_write_flush();
        }
        for(unsigned i=0;i<sizeof p;i++){
            while(!(USART2->SR&USART_SR_TXE))service();
            USART2->DR=p[i];
        }
    }
}


