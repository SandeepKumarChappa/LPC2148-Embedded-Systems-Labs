
#include <LPC214x.h>                  // Include LPC2148 microcontroller register definitions

// I2C control bit definitions
#define AA   (1U << 2)                // Bit 2: Assert Acknowledge
#define SI   (1U << 3)                // Bit 3: I2C Interrupt flag
#define STO  (1U << 4)                // Bit 4: Generate STOP condition
#define STA  (1U << 5)                // Bit 5: Generate START condition
#define I2EN (1U << 6)                // Bit 6: Enable I2C peripheral

// Slave address definition
#define SLAVE_ADDRESS 0xA0            // Slave address 0x50 with Write bit (0)

// Initialize PLL: CCLK = 60 MHz, PCLK = 15 MHz
void PLL_Init(void)
{
    PLL0CON = 0x01;                   // Enable PLL
    PLL0CFG = 0x24;                   // Configure PLL multiplier and divider

    PLL0FEED = 0xAA;                  // First PLL feed sequence value
    PLL0FEED = 0x55;                  // Second PLL feed sequence value

    while(!(PLL0STAT & (1U << 10)));  // Wait until PLL is locked

    PLL0CON = 0x03;                   // Enable PLL and connect it to the CPU

    PLL0FEED = 0xAA;                  // First PLL feed sequence value
    PLL0FEED = 0x55;                  // Second PLL feed sequence value

    VPBDIV = 0x00;                    // Set PCLK = CCLK/4 = 15 MHz
}

// Initialize UART0 for Virtual Terminal
void UART0_Init(void)
{
    PINSEL0 &= ~(0x0FU);              // Clear function bits for P0.0 and P0.1
    PINSEL0 |= (0x05U);               // Configure P0.0 as TXD0 and P0.1 as RXD0

    U0LCR = 0x83;                     // Enable DLAB and configure 8-bit data
    U0DLL = 98;                       // Set baud rate divisor low byte for 9600 baud
    U0DLM = 0;                        // Set baud rate divisor high byte to zero
    U0LCR = 0x03;                     // Disable DLAB; select 8-bit data, no parity, 1 stop bit

    U0FCR = 0x07;                     // Enable UART FIFO and reset TX/RX FIFOs
}

// Send one character through UART0
void UART0_Send(char data)
{
    while(!(U0LSR & (1U << 5)));      // Wait until UART transmitter is empty
    U0THR = data;                     // Write character into UART transmit register
}

// Send a string through UART0
void UART0_SendString(char *str)
{
    while(*str)                      // Continue until null character is reached
    {
        UART0_Send(*str++);           // Transmit current character and move to next
    }
}

// Initialize I2C0 as Slave
void I2C_Slave_Init(void)
{
    PINSEL0 &= ~(0x0FU << 4);         // Clear function bits for P0.2 and P0.3
    PINSEL0 |= (0x05U << 4);          // Configure P0.2 as SCL0 and P0.3 as SDA0

    I2C0CONCLR = 0x6C;                // Clear AA, SI, STA and I2EN control flags

    I2C0ADR = SLAVE_ADDRESS;          // Set the I2C slave address to 0x50

    I2C0CONSET = I2EN | AA;           // Enable I2C and enable acknowledgement
}

// Main function
int main(void)
{
    unsigned char received = 0;       // Variable to store data received from Master
    unsigned int received_flag = 0;   // Flag indicating whether data was received

    PLL_Init();                       // Initialize system clock
    UART0_Init();                     // Initialize UART0 for Virtual Terminal
    I2C_Slave_Init();                  // Initialize I2C0 in Slave mode

    UART0_SendString("I2C SLAVE STARTED\r\n"); // Display Slave startup message

    while(1)                          // Continuously monitor I2C communication
    {
        if(I2C0CONSET & SI)            // Check whether an I2C event has occurred
        {
            switch(I2C0STAT & 0xF8U)  // Read I2C status and mask unused lower bits
            {
                // Own SLA+W received and ACK returned
                case 0x60:
                    I2C0CONSET = AA;  // Enable acknowledgement for incoming data
                    I2C0CONCLR = SI;  // Clear SI flag to continue communication
                    break;            // Exit current switch case

                // Data received and ACK returned
                case 0x80:
                    received = I2C0DAT; // Read received byte from I2C data register
                    received_flag = 1;  // Indicate that data has been received

                    I2C0CONSET = AA;   // Enable acknowledgement for next byte
                    I2C0CONCLR = SI;   // Clear SI flag to continue communication
                    break;             // Exit current switch case

                // STOP or repeated START received
                case 0xA0:
                    I2C0CONSET = AA;   // Enable acknowledgement for future communication
                    I2C0CONCLR = SI;   // Clear SI flag
                    break;             // Exit current switch case

                // Own SLA+R received and ACK returned
                case 0xA8:
                    I2C0DAT = 'B';     // Load character B into the data register for transmission

                    I2C0CONSET = AA;   // Enable acknowledgement control
                    I2C0CONCLR = SI;   // Clear SI flag to transmit data
                    break;             // Exit current switch case

                // Data transmitted and ACK received
                case 0xB8:
                    I2C0CONCLR = AA;   // Disable ACK so the Master receives only one byte
                    I2C0CONCLR = SI;   // Clear SI flag to continue transmission
                    break;             // Exit current switch case

                // Data transmitted and NACK received
                case 0xC0:
                    I2C0CONSET = AA;   // Re-enable acknowledgement for future communication
                    I2C0CONCLR = SI;   // Clear SI flag

                    if(received_flag) // Check whether Master previously sent data
                    {
                        UART0_SendString("Received: "); // Display received data label
                        UART0_Send(received);           // Display received character
                        UART0_SendString("\r\n");       // Move to next line

                        UART0_SendString("Sent: B\r\n"); // Display transmitted response

                        received_flag = 0;              // Reset received data flag
                    }
                    break;                               // Exit current switch case

                // Default event handling
                default:
                    I2C0CONSET = AA;   // Enable acknowledgement
                    I2C0CONCLR = SI;   // Clear SI flag to continue I2C operation
                    break;             // Exit default case
            }
        }
    }
}
