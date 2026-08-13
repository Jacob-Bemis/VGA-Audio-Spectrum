#include "init.h"
#include "blink.h"
#include "../include/stm32f401xc.h"
#include <stdint.h>

static void delay(void);

static void delay(void) {
    volatile uint32_t count = 5000000;
    while(count--);
}

void blinkLED(void){
    while (1){
        GPIOC->ODR ^= 0x00002000; // toggles pin 13 to be on and off
        delay(); // estimates a 2 second delay
    }
}