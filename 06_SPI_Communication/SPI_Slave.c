
#include <LPC214x.h>

// SPI transfer complete flag
#define SPI_SPIF (1U << 7)

// Initialize PLL for 60 MHz CCLK and 15 MHz PCLK
void PLL_Init(void)
{
    PLL0CON = 0x01;
    PLL0CFG = 0x24;

    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    while(!(PLL0STAT & (1U << 10)));

    PLL0CON = 0x03;

    PLL0FEED = 0xAA;
    PLL0FEED = 0x55;

    VPBDIV = 0x00;
}

// Initialize UART0
void UART0_Init(void)
{
    PINSEL0 &= ~(0x0FU);
    PINSEL0 |= 0x05U;

    U0LCR = 0x83;
    U0DLL = 98;
    U0DLM = 0;
    U0LCR = 0x03;
    U0FCR = 0x07;
}

// Send character through UART0
void UART0_Send(char data)
{
    while(!(U0LSR & (1U << 5)));

    U0THR = data;
}

// Send string through UART0
void UART0_SendString(char *str)
{
    while(*str)
    {
        UART0_Send(*str++);
    }
}

// Initialize SPI0 as Slave
void SPI_Slave_Init(void)
{
    // Configure P0.4, P0.5, P0.6 and P0.7 for SPI0
    PINSEL0 &= ~(0xFFU << 8);
    PINSEL0 |=  (0x55U << 8);

    // Slave mode, CPHA=1, CPOL=0, MSB first
    S0SPCR = (1U << 3);

    // Preload response for first transfer
    S0SPDR = 'B';
}
// Main function
int main(void)
{
    unsigned char received;
    volatile unsigned int status;

    PLL_Init();
    UART0_Init();
    SPI_Slave_Init();

    UART0_SendString("SPI SLAVE STARTED\r\n");

    while(1)
    {
        // FIRST TRANSFER
        // Wait for Master to send A
        while(!(S0SPSR & (1U << 7)));

        // Read status register first
        status = S0SPSR;

        // Read received character and clear SPIF
        received = S0SPDR;

        // Prepare B for the next transfer
        S0SPDR = 'B';

        // Display received character
        UART0_SendString("Received from Master: ");
        UART0_Send(received);
        UART0_SendString("\r\n");

        // SECOND TRANSFER
        // Wait for Master's dummy byte
        while(!(S0SPSR & SPI_SPIF));

        // Read status register first
        status = S0SPSR;

        // Read second received byte
        received = S0SPDR;

        // Prepare response for the next transaction
        S0SPDR = 'B';

        // Display second received byte
        UART0_SendString("Received dummy byte: ");
        UART0_Send(received);
        UART0_SendString("\r\n");
    }
}
