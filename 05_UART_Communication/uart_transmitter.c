
#include <LPC214x.h>

// Initialize PLL for 60 MHz CCLK and 15 MHz PCLK
void PLL_Init(void)
{
    PLL0CON = 0x01;              // Enable PLL0
    PLL0CFG = 0x24;              // M = 5, P = 2

    PLL0FEED = 0xAA;             // Feed sequence
    PLL0FEED = 0x55;

    while(!(PLL0STAT & (1U << 10))); // Wait for PLL lock

    PLL0CON = 0x03;              // Enable and connect PLL0

    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    VPBDIV = 0x00;               // PCLK = CCLK/4
}

// Initialize UART0 and UART1
void UART_Init(void)
{
    // UART0: P0.0 = TXD0, P0.1 = RXD0
    PINSEL0 &= ~(0x0FU);
    PINSEL0 |= 0x05U;

    // UART1: P0.8 = TXD1, P0.9 = RXD1
    PINSEL0 &= ~(0x0FU << 16);
    PINSEL0 |= (0x05U << 16);

    // UART0 configuration
    U0LCR = 0x83;
    U0DLL = 98;
    U0DLM = 0;
    U0LCR = 0x03;
    U0FCR = 0x07;

    // UART1 configuration
    U1LCR = 0x83;
    U1DLL = 98;
    U1DLM = 0;
    U1LCR = 0x03;
    U1FCR = 0x07;
}

// Send character through UART0
void UART0_Send(char data)
{
    while(!(U0LSR & (1U << 5)));

    U0THR = data;
}

// Send character through UART1
void UART1_Send(char data)
{
    while(!(U1LSR & (1U << 5)));

    U1THR = data;
}

// Main function
int main(void)
{
    char data;

    PLL_Init();                  // Configure processor clock
    UART_Init();                 // Initialize both UARTs

    while(1)
    {
        // Receive data from Virtual Terminal
        if(U0LSR & 0x01U)
        {
            data = U0RBR;

            // Forward data to the other LPC
            UART1_Send(data);
        }

        // Receive data from the other LPC
        if(U1LSR & 0x01U)
        {
            data = U1RBR;

            // Display received data on Virtual Terminal
            UART0_Send(data);
        }
    }
}
