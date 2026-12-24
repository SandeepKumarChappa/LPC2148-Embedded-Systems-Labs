
#include <LPC214x.h>

// Slave select pin: P0.7
#define SPI_CS (1U << 7)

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

// Initialize SPI0 as Master
void SPI_Master_Init(void)
{
    // Configure P0.4, P0.5 and P0.6 for SPI0
    PINSEL0 &= ~(0x3FU << 8);
    PINSEL0 |=  (0x15U << 8);

    // Configure P0.7 as GPIO output for Slave Select
    PINSEL0 &= ~(3U << 14);

    IO0DIR |= SPI_CS;
    IO0SET = SPI_CS;

    // SPI clock = 15 MHz / 150 = 100 kHz
    S0SPCCR = 150;

    // Master mode, 8-bit, CPOL=0, CPHA=0
   S0SPCR = (1U << 5) | (1U << 3);
}

// Transfer one byte through SPI
unsigned char SPI_Transfer(unsigned char data)
{
    volatile unsigned int status;

    // Start SPI transfer
    S0SPDR = data;

    // Wait until transfer is complete
    while(!(S0SPSR & SPI_SPIF));

    // Read status register first
    status = S0SPSR;

    // Read received byte and clear SPIF
    return (unsigned char)S0SPDR;
}

// Small delay
void Delay(unsigned int count)
{
    volatile unsigned int i;

    for(i = 0; i < count; i++);
}

// Main function
int main(void)
{
    unsigned char received_first;
    unsigned char received_second;

    PLL_Init();
    UART0_Init();
    SPI_Master_Init();

    UART0_SendString("SPI MASTER STARTED\r\n");

    while(1)
    {
        // Select the Slave
        IO0CLR = SPI_CS;

        // First transfer: Send A
        received_first = SPI_Transfer('A');

        UART0_SendString("Master sent: A\r\n");

        // Allow slave to process A and prepare B
        Delay(100000);

        // Second transfer: Send dummy byte and receive B
        received_second = SPI_Transfer(0xFF);

        // Deselect the Slave
        IO0SET = SPI_CS;

        // Display received response
        UART0_SendString("Slave response: ");

        UART0_Send(received_second);
        UART0_SendString("\r\n");

        // Verify response
        if(received_second == 'B')
        {
            UART0_SendString("SUCCESS: Received B from Slave\r\n");
        }
        else
        {
            UART0_SendString("ERROR: Incorrect response\r\n");
        }

        UART0_SendString("------------------------\r\n");

        Delay(3000000);
    }
}
