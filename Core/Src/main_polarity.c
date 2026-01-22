#include "stm32f4xx.h"

void SystemInit(void) {
    // Включить HSI
    RCC->CR |= RCC_CR_HSION;
    while(!(RCC->CR & RCC_CR_HSIRDY));
}

// Простая задержка
void delay(uint32_t count) {
    for(volatile uint32_t i = 0; i < count; i++);
}

int main(void) {
    // Включить тактирование GPIOG
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;
    
    // Настроить PG13 как выход
    GPIOG->MODER &= ~(3U << 26);  // Очистить биты 26-27
    GPIOG->MODER |= (1U << 26);   // Установить 01 = Output
    
    // Бесконечный цикл с тестом полярности
    while(1) {
        // ТЕСТ 1: Активный HIGH (3.3V = светодиод горит)
        GPIOG->ODR |= (1U << 13);   // Установить HIGH
        delay(2000000);             // Ждать 2 сек
        
        // ТЕСТ 2: Активный LOW (0V = светодиод горит)  
        GPIOG->ODR &= ~(1U << 13);  // Установить LOW
        delay(2000000);             // Ждать 2 сек
        
        // ТЕСТ 3: Мигание с предполагаемой правильной полярностью
        for(int i = 0; i < 5; i++) {
            GPIOG->ODR ^= (1U << 13);  // Переключить
            delay(500000);              // Быстрое мигание
        }
    }
}