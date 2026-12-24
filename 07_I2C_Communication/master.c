
#include <LPC214x.h>                 // Include LPC2148 register definitions

// I2C control bit definitions
#define AA   (1U << 2)               // Bit 2: Assert Acknowledge
#define SI   (1U << 3)               // Bit 3: I2C Interrupt flag
#define STO  (1U << 4)               // Bit 4: Generate STOP condition
#define STA  (1U << 5)               // Bit 5: Generate START condition
#define I2EN (1U << 6)               // Bit 6: Enable I2C peripheral

// Slave address definitions
#define SLAVE_W  0xA0                // Slave address 0x50 with Write bit (0)
#define SLAVE_R  0xA1                // Slave address 0x50 with Read bit (1)

// Function prototype
void UART0_SendHex(unsigned char value); // Declare hexadecimal display function

// Global diagnostic variables
volatile unsigned char start_status = 0;  // Stores the START operation status
volatile unsigned char start_timeout = 0; // Indicates whether START timed out

// Initialize PLL: CCLK = 60 MHz, PCLK = 15 MHz
void PLL_Init(void)
{
    PLL0CON = 0x01;                  // Enable PLL
    PLL0CFG = 0x24;                  // Configure PLL multiplier and divider

    PLL0FEED = 0xAA;                 // First PLL feed sequence value
    PLL0FEED = 0x55;                 // Second PLL feed sequence value

    while(!(PLL0STAT & (1U << 10))); // Wait until PLL is locked

    PLL0CON = 0x03;                  // Enable PLL and connect it to the CPU

    PLL0FEED = 0xAA;                 // First feed sequence value
    PLL0FEED = 0x55;                 // Second feed sequence value

    VPBDIV = 0x00;                   // Set peripheral clock PCLK = CCLK/4 = 15 MHz
}

// Initialize UART0 for Virtual Terminal
void UART0_Init(void)
{
    PINSEL0 &= ~(0x0FU);             // Clear function bits for P0.0 and P0.1
    PINSEL0 |= (0x05U);               // Configure P0.0 as TXD0 and P0.1 as RXD0

    U0LCR = 0x83;                    // Enable DLAB and configure 8-bit data
    U0DLL = 98;                      // Set baud rate divisor low byte for 9600 baud
    U0DLM = 0;                       // Set baud rate divisor high byte to zero
    U0LCR = 0x03;                    // Disable DLAB; select 8-bit, no parity, 1 stop bit

    U0FCR = 0x07;                    // Enable UART FIFO and reset TX/RX FIFOs
}

// Send one character through UART0
void UART0_Send(char data)
{
    while(!(U0LSR & (1U << 5)));     // Wait until UART transmitter is empty
    U0THR = data;                    // Write character into UART transmit register
}

// Send a string through UART0
void UART0_SendString(char *str)
{
    while(*str)                     // Continue until the null character is reached
    {
        UART0_Send(*str++);          // Transmit current character and move to next
    }
}

// Initialize I2C0 as Master
void I2C_Master_Init(void)
{
    // Configure I2C0 pins
    PINSEL0 &= ~(0x0FU << 4);        // Clear function bits for P0.2 and P0.3
    PINSEL0 |= (0x05U << 4);         // Select P0.2 = SCL0 and P0.3 = SDA0

    // Configure I2C clock frequency
    I2C0SCLH = 75;                   // Set SCL high time
    I2C0SCLL = 75;                   // Set SCL low time (approximately 100 kHz)

    I2C0CONCLR = 0x6C;               // Clear AA, SI, STA and I2EN control flags

    I2C0CONSET = I2EN;               // Enable I2C0 peripheral
}

// Wait for I2C operation to complete
unsigned int I2C_Wait(void)
{
    unsigned int timeout = 5000000; // Initialize software timeout counter

    while(!(I2C0CONSET & SI))        // Wait until the I2C SI flag becomes 1
    {
        if(--timeout == 0)           // Decrease timeout counter and check for timeout
        {
            return 0;                // Return failure if operation takes too long
        }
    }

    return 1;                        // Return success when SI flag is set
}

// Generate START condition
unsigned int I2C_Start(void)
{
    I2C0CONSET = STA;                // Request START condition on I2C bus

    I2C0CONCLR = SI;                 // Clear SI flag to begin START operation

    if(!I2C_Wait())                  // Wait for START operation to complete
    {
        start_timeout = 1;           // Record that START operation timed out
        start_status = I2C0STAT & 0xF8U; // Save current I2C status
        return 0;                    // Return failure
    }

    start_status = I2C0STAT & 0xF8U; // Read and save the current I2C status
    start_timeout = 0;               // Clear timeout indicator

    if(start_status == 0x08U)        // Check whether START was transmitted successfully
    {
        I2C0CONCLR = STA;            // Clear START request bit
        return 1;                    // Return success
    }

    return 0;                        // Return failure if START status is unexpected
}

// Write one byte to Slave
unsigned int I2C_WriteByte(unsigned char data)
{
    I2C0DAT = SLAVE_W;               // Load slave address with Write bit

    I2C0CONCLR = STA | SI;           // Clear START and SI flags to transmit address

    if(!I2C_Wait())                  // Wait for address transmission to complete
    {
        return 0;                    // Return failure on timeout
    }

    if((I2C0STAT & 0xF8U) != 0x18U)  // Check for SLA+W transmitted and ACK received
    {
        return 0;                    // Return failure if slave does not acknowledge
    }

    I2C0DAT = data;                  // Load data byte into I2C data register

    I2C0CONCLR = SI;                 // Clear SI flag to transmit data byte

    if(!I2C_Wait())                  // Wait for data transmission to complete
    {
        return 0;                    // Return failure on timeout
    }

    return ((I2C0STAT & 0xF8U) == 0x28U); // Return success if data was acknowledged
}

// Read one byte from Slave
unsigned int I2C_ReadByte(unsigned char *data)
{
    I2C0DAT = SLAVE_R;               // Load slave address with Read bit

    I2C0CONCLR = STA | SI;           // Clear START and SI flags to transmit address

    if(!I2C_Wait())                  // Wait for address transmission to complete
    {
        return 0;                    // Return failure on timeout
    }

    if((I2C0STAT & 0xF8U) != 0x40U)  // Check whether SLA+R was acknowledged
    {
        return 0;                    // Return failure if address was not acknowledged
    }

    I2C0CONCLR = AA;                 // Disable ACK to send NACK after one received byte
    I2C0CONCLR = SI;                 // Clear SI flag to receive data

    if(!I2C_Wait())                  // Wait for data reception to complete
    {
        return 0;                    // Return failure on timeout
    }

    if((I2C0STAT & 0xF8U) != 0x58U)  // Check for data received and NACK returned
    {
        return 0;                    // Return failure if expected status is not received
    }

    *data = I2C0DAT;                 // Read received byte from I2C data register

    return 1;                        // Return success
}

// Convert and display an 8-bit hexadecimal value
void UART0_SendHex(unsigned char value)
{
    const char hex[] = "0123456789ABCDEF"; // Lookup table for hexadecimal digits

    UART0_Send(hex[(value >> 4) & 0x0F]);  // Extract and transmit upper hexadecimal digit
    UART0_Send(hex[value & 0x0F]);        // Extract and transmit lower hexadecimal digit
}

// Generate STOP condition
void I2C_Stop(void)
{
    I2C0CONSET = STO;                // Request STOP condition on I2C bus
    I2C0CONCLR = SI;                 // Clear SI flag
}

// Main function
int main(void)
{
    unsigned char received;         // Variable to store received character
    unsigned int i;                 // Loop counter for software delays
    unsigned int stage;              // Stores the current communication stage
    unsigned int success;            // Indicates whether communication succeeded

    PLL_Init();                      // Initialize system clock
    UART0_Init();                    // Initialize UART0 for Virtual Terminal
    I2C_Master_Init();                // Initialize I2C0 in Master mode

    UART0_SendString("I2C MASTER STARTED\r\n"); // Display Master startup message

    while(1)                         // Repeat communication continuously
    {
        success = 0;                 // Reset communication success flag
        stage = 0;                   // Reset communication stage

        // Step 1: Generate START
        if(I2C_Start())               // Check whether START was generated successfully
        {
            stage = 1;                // Update communication stage

            // Step 2: Send data A
            if(I2C_WriteByte('A'))    // Send character A to Slave
            {
                stage = 2;            // Update communication stage

                I2C_Stop();           // Generate STOP condition

                // Wait for STOP condition to complete
                for(i = 0; i < 10000; i++); // Small software delay

                // Step 3: Generate another START
                if(I2C_Start())       // Request a new START condition
                {
                    stage = 3;        // Update communication stage

                    // Step 4: Read response B
                    if(I2C_ReadByte(&received)) // Receive one byte from Slave
                    {
                        success = 1;  // Mark communication as successful
                    }
                }
            }
        }

        I2C_Stop();                   // Generate STOP condition after transaction

        if(success)                   // Check whether communication succeeded
        {
            UART0_SendString("Sent: A\r\n"); // Display transmitted character
            UART0_SendString("Received: ");  // Display received message label
            UART0_Send(received);             // Display received character
            UART0_SendString("\r\n");         // Move to next line
        }
        else                          // Execute if communication failed
        {
            UART0_SendString("I2C ERROR AT STAGE: "); // Display error stage
            UART0_Send('0' + stage);                // Display stage number

            UART0_SendString("\r\nI2C STATUS: 0x"); // Display status label
            UART0_SendHex(start_status);            // Display saved START status

            UART0_SendString("\r\nSTART TIMEOUT: "); // Display timeout label
            UART0_Send('0' + start_timeout);         // Display timeout value

            UART0_SendString("\r\n");                // Move to next line
        }

        for(i = 0; i < 2000000; i++); // Delay before next communication cycle
    }
}
