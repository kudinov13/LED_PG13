#include "stm32f4xx.h"

// ОБЯЗАТЕЛЬНО ДОБАВЬ ЭТУ ФУНКЦИЮ!
void SystemInit(void) {
    // Минимальная инициализация
    // 1. Включить HSI
    RCC->CR |= RCC_CR_HSION;
    
    // 2. Ждать готовности HSI
    while((RCC->CR & RCC_CR_HSIRDY) == 0);
    
    // 3. Настроить тактирование
    RCC->CFGR = 0x00000000;  // Сбросить все
    RCC->CFGR |= RCC_CFGR_SW_HSI;  // Выбрать HSI
    
    // 4. Ждать переключения
    while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI);
}

void delay(uint32_t count) {
    for(volatile uint32_t i = 0; i < count; i++);
}

int main(void) {

    // ТОЛЬКО GPIOG + диагностические сообщения через PA2 (UART TX)
    
    // 1. Включить GPIOA (для диагностики) и GPIOG
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOGEN;
    
    // 2. Настроить PA2 как выход (можно проверить осциллографом)
    GPIOA->MODER |= (1U << 4);  // PA2 output
    
    // 3. Настроить PG13 как выход
    GPIOG->MODER |= (1U << 26);  // PG13 output
    
    // Диагностический сигнал на PA2
    GPIOA->ODR ^= (1U << 2);  // Переключить PA2
    
    while(1) {
        // ЦИКЛ A: PG13 HIGH, PA2 HIGH
        GPIOG->ODR |= (1U << 13);   // PG13 = 1
        GPIOA->ODR |= (1U << 2);    // PA2 = 1
        delay(1000000);
        
        // ЦИКЛ B: PG13 LOW, PA2 LOW  
        GPIOG->ODR &= ~(1U << 13);  // PG13 = 0
        GPIOA->ODR &= ~(1U << 2);   // PA2 = 0
        delay(1000000);
    }
    
    return 0;
}