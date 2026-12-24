
#include <LPC214x.h>          // LPC2148 register definitions

#define LED (1U << 10)        // LED connected to P0.10

// Software delay function
void delay(unsigned int count)
{
    volatile unsigned int i;

    for(i = 0; i < count; i++);
}

// Main function
int main(void)
{
    // Configure P0.10 as GPIO
    PINSEL0 &= ~(3U << 20);

    // Configure P0.10 as output
    IO0DIR |= LED;

    while(1)
    {
        IO0SET = LED;         // Set P0.10 HIGH - LED ON

        delay(10000000);        // Delay

        IO0CLR = LED;         // Set P0.10 LOW - LED OFF

        delay(10000000);        // Delay
    }
}
