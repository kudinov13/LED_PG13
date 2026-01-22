.syntax unified
.cpu cortex-m4
.fpu softvfp
.thumb

.global g_pfnVectors
.global Default_Handler
.global Reset_Handler

.extern SystemInit
.extern main

/* Секция векторов прерываний */
.section .isr_vector,"a",%progbits
.type g_pfnVectors, %object
.size g_pfnVectors, .-g_pfnVectors

g_pfnVectors:
    .word   0x20030000             /* Начало стека - АБСОЛЮТНЫЙ АДРЕС */
    .word   Reset_Handler          /* Reset Handler */
    .word   NMI_Handler            /* NMI Handler */
    .word   HardFault_Handler      /* Hard Fault Handler */
    .word   MemManage_Handler      /* MPU Fault Handler */
    .word   BusFault_Handler       /* Bus Fault Handler */
    .word   UsageFault_Handler     /* Usage Fault Handler */
    .word   0                      /* Reserved */
    .word   0                      /* Reserved */
    .word   0                      /* Reserved */
    .word   0                      /* Reserved */
    .word   SVC_Handler            /* SVCall Handler */
    .word   DebugMon_Handler       /* Debug Monitor Handler */
    .word   0                      /* Reserved */
    .word   PendSV_Handler         /* PendSV Handler */
    .word   SysTick_Handler        /* SysTick Handler */

/* Текстовая секция (код) */
.section .text

/* Reset Handler */
.thumb_func
Reset_Handler:
    /* 1. Установить стек */
    ldr   r0, =0x20030000
    mov   sp, r0
    
    /* 2. Вызвать SystemInit (если есть) */
    ldr   r0, =SystemInit
    blx   r0
    
    /* 3. Вызвать main */
    ldr   r0, =main
    blx   r0
    
    /* 4. Если main вернулся (не должен) */
LoopForever:
    b     LoopForever

/* Default Handler для неиспользуемых прерываний */
.thumb_func
Default_Handler:
    b     .

/* Простые обработчики исключений */
.thumb_func
NMI_Handler:           b Default_Handler
HardFault_Handler:     b Default_Handler
MemManage_Handler:     b Default_Handler
BusFault_Handler:      b Default_Handler
UsageFault_Handler:    b Default_Handler
SVC_Handler:           b Default_Handler
DebugMon_Handler:      b Default_Handler
PendSV_Handler:        b Default_Handler
SysTick_Handler:       b Default_Handler