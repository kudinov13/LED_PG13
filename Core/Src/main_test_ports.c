#include "stm32f4xx.h"

void SystemInit(void) {
    // Минимальная инициализация - только HSI
    RCC->CR |= RCC_CR_HSION;
    while((RCC->CR & RCC_CR_HSIRDY) == 0);
}

// Простая задержка
void delay(uint32_t count) {
    for(volatile uint32_t i = 0; i < count; i++);
}

int main(void) {
    // Включаем тактирование ВСЕХ портов
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN |
                    RCC_AHB1ENR_GPIOCEN | RCC_AHB1ENR_GPIODEN |
                    RCC_AHB1ENR_GPIOEEN | RCC_AHB1ENR_GPIOFEN |
                    RCC_AHB1ENR_GPIOGEN | RCC_AHB1ENR_GPIOHEN;
    
    // Настраиваем разные пины как выходы
    
    // 1. PORTA: PA5 (часто LED на отладочных платах)
    GPIOA->MODER |= (1U << 10);  // PA5 output
    
    // 2. PORTB: PB0, PB7, PB14 (популярные для LED)
    GPIOB->MODER |= (1U << 0);   // PB0 output
    GPIOB->MODER |= (1U << 14);  // PB7 output  
    GPIOB->MODER |= (1U << 28);  // PB14 output
    
    // 3. PORTC: PC13 (часто синяя кнопка, но может быть LED)
    GPIOC->MODER |= (1U << 26);  // PC13 output
    
    // 4. PORTD: PD12, PD13, PD14, PD15
    GPIOD->MODER |= (1U << 24);  // PD12 output
    GPIOD->MODER |= (1U << 26);  // PD13 output
    GPIOD->MODER |= (1U << 28);  // PD14 output
    GPIOD->MODER |= (1U << 30);  // PD15 output
    
    // 5. PORTE: PE1, PE2, PE3
    GPIOE->MODER |= (1U << 2);   // PE1 output
    GPIOE->MODER |= (1U << 4);   // PE2 output
    GPIOE->MODER |= (1U << 6);   // PE3 output
    
    // 6. PORTF: PF6, PF7, PF8, PF9, PF10
    GPIOF->MODER |= (1U << 12);  // PF6 output
    GPIOF->MODER |= (1U << 14);  // PF7 output
    GPIOF->MODER |= (1U << 16);  // PF8 output
    GPIOF->MODER |= (1U << 18);  // PF9 output
    GPIOF->MODER |= (1U << 20);  // PF10 output
    
    // 7. PORTG: PG13 (наш основной LED)
    GPIOG->MODER |= (1U << 26);  // PG13 output
    
    // 8. PORTH: PH0, PH1
    GPIOH->MODER |= (1U << 0);   // PH0 output
    GPIOH->MODER |= (1U << 2);   // PH1 output
    
    // Бесконечный цикл теста
    while(1) {
        // ЦИКЛ 1: Включить ВСЕ светодиоды
        GPIOA->ODR |= (1U << 5);     // PA5 HIGH
        
        GPIOB->ODR |= (1U << 0);     // PB0 HIGH
        GPIOB->ODR |= (1U << 7);     // PB7 HIGH
        GPIOB->ODR |= (1U << 14);    // PB14 HIGH
        
        GPIOC->ODR |= (1U << 13);    // PC13 HIGH
        
        GPIOD->ODR |= (1U << 12);    // PD12 HIGH
        GPIOD->ODR |= (1U << 13);    // PD13 HIGH
        GPIOD->ODR |= (1U << 14);    // PD14 HIGH
        GPIOD->ODR |= (1U << 15);    // PD15 HIGH
        
        GPIOE->ODR |= (1U << 1);     // PE1 HIGH
        GPIOE->ODR |= (1U << 2);     // PE2 HIGH
        GPIOE->ODR |= (1U << 3);     // PE3 HIGH
        
        GPIOF->ODR |= (1U << 6);     // PF6 HIGH
        GPIOF->ODR |= (1U << 7);     // PF7 HIGH
        GPIOF->ODR |= (1U << 8);     // PF8 HIGH
        GPIOF->ODR |= (1U << 9);     // PF9 HIGH
        GPIOF->ODR |= (1U << 10);    // PF10 HIGH
        
        GPIOG->ODR |= (1U << 13);    // PG13 HIGH
        GPIOG->ODR |= (1U << 14);    // PG14 HIGH
        
        GPIOH->ODR |= (1U << 0);     // PH0 HIGH
        GPIOH->ODR |= (1U << 1);     // PH1 HIGH
        
        delay(2000000);  // Ждать 2 секунды
        
        // ЦИКЛ 2: Выключить ВСЕ светодиоды
        GPIOA->ODR &= ~(1U << 5);    // PA5 LOW
        
        GPIOB->ODR &= ~((1U << 0) | (1U << 7) | (1U << 14));
        GPIOC->ODR &= ~(1U << 13);
        GPIOD->ODR &= ~((1U << 12) | (1U << 13) | (1U << 14) | (1U << 15));
        GPIOE->ODR &= ~((1U << 1) | (1U << 2) | (1U << 3));
        GPIOF->ODR &= ~((1U << 6) | (1U << 7) | (1U << 8) | (1U << 9) | (1U << 10));
        GPIOG->ODR &= ~(1U << 13);
        GPIOH->ODR &= ~((1U << 0) | (1U << 1));
        
        delay(2000000);  // Ждать 2 секунды
    }
    
    return 0;
}