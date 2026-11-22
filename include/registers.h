#ifndef REGISTERS_H
#define REGISTERS_H

// RCC registers
#define RCC_CR ((volatile unsigned int *)0x40023800)
#define RCC_CFGR ((volatile unsigned int *)0x40023808)
#define RCC_PLLCFGR ((volatile unsigned int *)0x40023804)
#define RCC_AHB1ENR ((volatile unsigned int *)0x40023830)
#define RCC_APB1ENR ((volatile unsigned int *)0x40023840)

// Flash interface registers
#define FLASH_ACR ((volatile unsigned int *)0x40023C00)

// TIM2 registers
#define TIM2_PSC ((volatile unsigned int *)0x40000028)
#define TIM2_ARR ((volatile unsigned int *)0x4000002C)
#define TIM2_EGR ((volatile unsigned int *)0x40000014)
#define TIM2_SR ((volatile unsigned int *)0x40000010)
#define TIM2_CR1 ((volatile unsigned int *)0x40000000)
#define TIM2_CNT ((volatile unsigned int *)0x40000024)

// USART2 registers
#define USART_SR ((volatile unsigned int *)0x40004400)
#define USART_DR ((volatile unsigned int *)0x40004404)
#define USART_BRR ((volatile unsigned int *)0x40004408)
#define USART_CR1 ((volatile unsigned int *)0x4000440C)


// GPIO registers
#define GPIOA_MODER ((volatile unsigned int *)0x40020000)
#define GPIOA_AFRL ((volatile unsigned int *)0x40020020)
#define GPIOB_MODER ((volatile unsigned int *)0x40020400)
#define GPIOB_PUPDR ((volatile unsigned int *)0x4002040C)
#define GPIOB_ODR ((volatile unsigned int *)0x40020414)
#define GPIOB_IDR ((volatile unsigned int *)0x40020410)

#endif
