/* PSoC 4, Lab 1, variant 3. Clock_1 = 500 kHz. */
#include "project.h"
#define PERIOD_TICKS 250u
#define DEBOUNCE_TICKS 60u
#define MEASURE_HANDLER 1
#define WORK_ITERATIONS 32u
static volatile uint32 isr_count;
static uint32 lastPress;
static uint8 pressedBefore;
static uint8 ledOn;

CY_ISR(Timer_ISR_Handler)
{
#if MEASURE_HANDLER
    Pin_ISR_Write(1u);
#else
    Pin_ISR_Write((uint8)!Pin_ISR_Read());
#endif
    Timer_1_ClearInterrupt(Timer_1_INTR_MASK_TC);
    ++isr_count;
    {
        volatile uint32 k;
        for (k=0u; k<WORK_ITERATIONS; ++k) { }
    }
#if MEASURE_HANDLER
    Pin_ISR_Write(0u);
#endif
}

CY_ISR(Button_ISR_Handler)
{
    uint32 now = isr_count;
    if (Pin_Button_ClearInterrupt() == 0u) return;
    if (!pressedBefore || (uint32)(now-lastPress) >= DEBOUNCE_TICKS) {
        lastPress = now;
        pressedBefore = 1u;
        ledOn ^= 1u;
        Pin_LED_Write((uint8)!ledOn); /* active low */
    }
}

int main(void)
{
    Pin_ISR_Write(0u);
    Pin_LED_Write(1u);
    Clock_1_Start();
    Timer_1_Init();
    Timer_1_WritePeriod(PERIOD_TICKS - 1u);
    Timer_1_WriteCounter(0u);
    Timer_1_SetInterruptMode(Timer_1_INTR_MASK_TC);
    Timer_1_ClearInterrupt(Timer_1_INTR_MASK_TC);
    (void)Pin_Button_ClearInterrupt();
    isr_Timer_StartEx(Timer_ISR_Handler);
    isr_Button_StartEx(Button_ISR_Handler);
    CyGlobalIntEnable;
    Timer_1_Enable();
    for (;;) {
        Pin_Main_Write(1u);
        CyDelay(2u);
        Pin_Main_Write(0u);
        CyDelay(2u);
    }
}
