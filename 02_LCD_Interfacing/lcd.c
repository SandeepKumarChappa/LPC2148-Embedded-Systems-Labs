
#include <LPC214x.h>          // Include LPC2148 microcontroller register definitions

#define LCD_DATA_MASK (0xFFU << 16) // Select GPIO pins P1.16 to P1.23 for LCD data
#define RS (1U << 8)                // Define P0.8 as the LCD Register Select pin
#define EN (1U << 9)                // Define P0.9 as the LCD Enable pin

// Function to generate a software delay
void delay(unsigned int count)
{
    unsigned int i, j;             // Declare loop variables

    for(i = 0; i < count; i++)     // Repeat the outer loop according to count
        for(j = 0; j < 6000; j++);  // Execute an empty loop to create delay
}

// Function to send a command to the LCD
void lcd_command(unsigned char cmd)
{
    IO1CLR = LCD_DATA_MASK;        // Clear P1.16 to P1.23 before sending a command

    IO1SET = ((unsigned int)cmd << 16) & LCD_DATA_MASK;
    // Shift the 8-bit command to P1.16-P1.23 and write it to the LCD data pins

    IO0CLR = RS;                   // Set RS = 0 to select the LCD command register

    IO0SET = EN;                   // Set Enable pin HIGH to start data transfer
    delay(1);                      // Wait briefly so the LCD can read the command
    IO0CLR = EN;                   // Set Enable pin LOW to latch the command
    delay(2);                      // Wait for the LCD to complete command execution
}

// Function to send a character (data) to the LCD
void lcd_data(unsigned char data)
{
    IO1CLR = LCD_DATA_MASK;        // Clear the previous data from the LCD data pins

    IO1SET = ((unsigned int)data << 16) & LCD_DATA_MASK;
    // Shift the character data to P1.16-P1.23 and send it to the LCD

    IO0SET = RS;                   // Set RS = 1 to select the LCD data register
    IO0SET = EN;                   // Set Enable pin HIGH to start data transfer
    delay(1);                      // Wait briefly for the LCD to read the character
    IO0CLR = EN;                   // Set Enable pin LOW to latch the character
    delay(2);                      // Wait for the LCD to process the character
}

// Function to display a complete string on the LCD
void lcd_string(char *str)
{
    while(*str)                   // Continue until the null character '\0' is reached
        lcd_data(*str++);          // Send the current character and move to the next
}

// Function to initialize the LCD
void lcd_init(void)
{
    delay(20);                     // Wait for LCD power-up stabilization
    lcd_command(0x38);             // Select 8-bit mode and 2-line LCD operation
    lcd_command(0x0C);             // Turn ON display and turn OFF cursor
    lcd_command(0x06);             // Set cursor to move right after each character
    lcd_command(0x01);             // Clear the LCD display
    delay(5);                      // Wait for the clear-display operation to finish
}

// Main function: program execution starts here
int main(void)
{
    // Select GPIO function for P0.8 and P0.9
    PINSEL0 &= ~((3U << 16) | (3U << 18)); // Configure P0.8 and P0.9 as GPIO pins

    // Select GPIO function for P1.16-P1.23
    PINSEL2 = 0x00000000;          // Configure Port 1 pins as GPIO (check device-specific pin configuration)

    // Configure LCD pins as outputs
    IO0DIR |= RS | EN;             // Configure P0.8 and P0.9 as output pins
    IO1DIR |= LCD_DATA_MASK;       // Configure P1.16-P1.23 as output pins

    lcd_init();                    // Initialize the LCD

    lcd_command(0x81);             // Move cursor to row 1, column 2
    lcd_string("Welcome to AIT");  // Display the first message on the LCD

    lcd_command(0xC0);             // Move cursor to row 2, column 1
    lcd_string("M.Tech VLSI & ES");// Display the second message on the LCD

    while(1);                      // Keep the program running continuously
}
