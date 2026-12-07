#ifndef D28_KEY_IO_H
#define D28_KEY_IO_H
#include <stdint.h>

#define GPIOA_IDR  (*(volatile const uint32_t *)0x40020010u)
#define GPIOB_BSRR (*(volatile uint32_t *)0x40020418u)

int gpio_input_level(uint32_t idr, unsigned int pin);
void run_key_loop(void);
#endif
