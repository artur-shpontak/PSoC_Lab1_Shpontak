#define main board
#include "lab1.c"
#undef main
int main(void){
assert(PERIOD_TICKS==250);Button_ISR_Handler();assert(ledOn==1);
Button_ISR_Handler();assert(ledOn==1);
for(int i=0;i<60;i++)Timer_ISR_Handler();
assert(isr_count==60);Button_ISR_Handler();assert(ledOn==0);
puts("period=249, timer calls=60, button: ON, ON, OFF");
assert(led==1 && pin==0);
lastPress=0xfffffff0u;
isr_count=43;Button_ISR_Handler();assert(!ledOn);
isr_count=44;Button_ISR_Handler();assert(ledOn && led==0);
puts("counter wrap: 59 ticks ignored, 60 ticks accepted");
puts("PASS 1");return 0;}