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
    .word   _estack                 /* Начало стека */
    .word   Reset_Handler           /* Reset Handler */
    .word   NMI_Handler             /* NMI Handler */
    .word   HardFault_Handler       /* Hard Fault Handler */
    .word   MemManage_Handler       /* MPU Fault Handler */
    .word   BusFault_Handler        /* Bus Fault Handler */
    .word   UsageFault_Handler      /* Usage Fault Handler */
    .word   0                       /* Reserved */
    .word   0                       /* Reserved */
    .word   0                       /* Reserved */
    .word   0                       /* Reserved */
    .word   SVC_Handler             /* SVCall Handler */
    .word   DebugMon_Handler        /* Debug Monitor Handler */
    .word   0                       /* Reserved */
    .word   PendSV_Handler          /* PendSV Handler */
    .word   SysTick_Handler         /* SysTick Handler */

    /* Здесь могут быть внешние прерывания */

.text
/* Reset Handler */
.thumb_func
Reset_Handler:
    /* Инициализация стека */
    ldr   sp, =_estack
    
    /* Вызов SystemInit (если есть) */
    bl    SystemInit
    
    /* Вызов main */
    bl    main
    
    /* Если main вернулся (не должен) */
LoopForever:
    b     LoopForever

/* Default Handler для неиспользуемых прерываний */
.thumb_func
Default_Handler:
    b     .

/* Обработчики исключений (просто вешают систему) */
.thumb_func
NMI_Handler:
HardFault_Handler:
MemManage_Handler:
BusFault_Handler:
UsageFault_Handler:
SVC_Handler:
DebugMon_Handler:
PendSV_Handler:
SysTick_Handler:
    b     .

/* Символ для линкера */
_estack = 0x20030000