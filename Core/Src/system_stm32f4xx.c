#include "stm32f4xx.h"

uint32_t SystemCoreClock = 16000000;

/* Таблица прескалеров AHB для HAL */
const uint8_t AHBPrescTable[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};

void SystemInit(void) {
    /* FPU settings */
    #if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    SCB->CPACR |= ((3UL << 10*2)|(3UL << 11*2));
    #endif
    
    /* Reset the RCC clock configuration */
    RCC->CR |= (uint32_t)0x00000001;   /* Set HSION bit */
    RCC->CFGR = 0x00000000;            /* Reset CFGR register */
    RCC->CR &= (uint32_t)0xFEF6FFFF;   /* Reset HSEON, CSSON and PLLON bits */
    RCC->PLLCFGR = 0x24003010;         /* Reset PLLCFGR register */
    RCC->CR &= (uint32_t)0xFFFBFFFF;   /* Reset HSEBYP bit */
    RCC->CIR = 0x00000000;             /* Disable all interrupts */
    
    /* Configure the System clock source, PLL Multiplier and Divider factors,
       AHB/APBx prescalers and Flash settings */
    /* Set HSI as system clock source */
    RCC->CFGR &= (uint32_t)((uint32_t)~(RCC_CFGR_SW));
    RCC->CFGR |= (uint32_t)RCC_CFGR_SW_HSI;
    
    /* Wait till HSI is used as system clock source */
    while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI)
    {
    }
    
    /* Update the SystemCoreClock variable */
    SystemCoreClock = 16000000;
}

void SystemCoreClockUpdate(void) {
    SystemCoreClock = 16000000;
}