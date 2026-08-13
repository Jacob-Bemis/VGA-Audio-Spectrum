#include "init.h"
#include "../include/stm32f401xc.h"

void clockSetup(void){
    RCC->CR |= 0x00010000; // enables the HSEON bit  
    while (1){
        uint32_t HSERDY_bit = RCC->CR >> 17;
        if ((HSERDY_bit & 1) == 1){
            break;
        }
    }
    RCC->PLLCFGR &= 0; 
    RCC->PLLCFGR |= 0x06414819;
    RCC->CR |= 0x01000000;
    while (1){
        uint32_t PLLRDY_bit = RCC->CR >> 25;
        if ((PLLRDY_bit & 1) == 1){
            break;
        }
    }
    
}

void gpioInit(void){
    RCC->AHB1ENR |= 0x00000001; // sets bit 0 to enable clock for port A
    RCC -> APB1ENR |= 0x00000003; // sets bit 0 and bit 1 to enable clock for TIM3 and TIM 2
    GPIOA->MODER &=  0xFFFFC03C; /*Clears bits 1 and 0 for PA0(HSYNC), clears bits 13 and 12 for PA6(VSYNC)
                                    clears bits 7 and 6 for PA3(GREEN), clears bits 8 and 9 for PA4(RED), clears bits 11 and 10 for PA5 (BLUE)*/
    GPIOA->MODER |= 0x00002542; //Configures pins so that VSYNC and HSYNC are alternate function and RGB are general purpose
    GPIOA->AFR[0] &= 0XF0FFFFF0; 
    GPIOA->AFR[0] |= 0X02000001; // sets the bits to configure the AF number 
    GPIOA->OTYPER &= 0xFFFFFF86; // clears bits 0,6,4,3,5 to set these pins to push-pull output
    GPIOA->OSPEEDR &= 0xFFFFC03C; // clears the bits for RGB pins and HSYNC and VSYNC pins
    GPIOA->OSPEEDR |= 0x00001FC1; // sets the RGB pins to be very high speed and the VSYNC and HSYNC pins to medium speed
}

void timerInit(void){
    TIM3->PSC &= 0; // clears PSC
    TIM3->ARR &=0; //clears ARR
    TIM3->ARR |= 524;
    TIM3->CCR1 &=0;
    TIM3->CCR1 |= 2;
    TIM3->CCMR1 &= 0xFFFFFF8F; // clears OC1M
    TIM3->CCMR1 |= 0x00000070; //sets OC1M to 111
    TIM3->CCER |= 0X00000001; // sets CC1E to 1
    TIM3->SMCR &= 0xFFFFFF88; //clears bits for SMS and TS 
    TIM3->SMCR |= 0x00000017; // sets TS to ITR1 and SMS to external clock mode
    TIM2->CR2 &= 0xFFFFFF8F; // clears MMS
    TIM2->CR2 |= 0x00000020; // sets MMS to Update 
   

    TIM2->PSC &= 0; // clears PSC
    TIM2->ARR &=0; //clears ARR
    TIM2->ARR |= 2399;
    TIM2->CCR1 &=0;
    TIM2->CCR1 |= 288;
    TIM2->CCMR1 &= 0xFFFFFF8F; // clears OC1M
    TIM2->CCMR1 |= 0x00000070; //sets OC1M to 111
    TIM2->CCER |= 0X00000001; // sets CC1E to 1

    TIM3->CR1 |= 0x00000001; // sets CEN to 1 
    TIM2->CR1 |= 0x00000001; // sets CEN to 1 

}
