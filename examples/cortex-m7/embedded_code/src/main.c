#include <stdio.h>
#include "ARMCM7.h"
#include <core_cm7.h>

volatile uint32_t msTicks = 0; // Counts milliseconds

// SysTick Interrupt Handler (fires every 1 ms)
void SysTick_Handler(void) {
    msTicks++;
}

// Delay function using global tick count
void Delay_ms(uint32_t delay_info) {
    uint32_t startTick = msTicks;
    while ((msTicks - startTick) < delay_info);
}

int main(int argc, char** argv)
{
    printf("Hello from Qbox (Cortex-M7 semihosting)!\n");
    // Configure SysTick to trigger an interrupt every 1 millisecond
    // SystemCoreClock holds your Cortex-M7 core frequency (e.g., 30MHz)
    if (SysTick_Config(SystemCoreClock / 1000)) {
        printf("Error: Failed to configure SysTick\n");
        return 1;
    }
    int count = 0;
    while (count < 5) {
        printf("Count: %d\n", count);
        count++;
        Delay_ms(1000); // Delay for 1000 milliseconds (1 second)
    }
    printf("Exiting Qbox (Cortex-M7 semihosting)!\n");

    return 0;
}
