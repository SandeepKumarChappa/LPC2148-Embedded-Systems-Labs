
#include <LPC214x.h>
#include <stdio.h>

// LCD control pins
#define RS (1U << 8)
#define EN (1U << 9)

// Function declarations (prototypes)
void delay(unsigned int count);
void LCD_Init(void);
void LCD_Command(unsigned char cmd);
void LCD_Data(unsigned char data);
void LCD_String(char *str);
void ADC_Init(void);
unsigned int ADC_Read(void);

// Delay function
void delay(unsigned int count)
{
    unsigned int i, j;

    for(i = 0; i < count; i++)
    {
        for(j = 0; j < 6000; j++);
    }
}

// Initialize LCD
void LCD_Init(void)
{
    IO1DIR |= (0xFFU << 16);    // P1.16-P1.23 as outputs
    IO0DIR |= RS | EN;          // P0.8 and P0.9 as outputs

    delay(20);

    LCD_Command(0x38);          // 8-bit, 2-line LCD
    LCD_Command(0x0C);          // Display ON, cursor OFF
    LCD_Command(0x06);          // Auto increment cursor
    LCD_Command(0x01);          // Clear LCD

    delay(5);
}

// Send command to LCD
void LCD_Command(unsigned char cmd)
{
    IO0CLR = RS;                // RS = 0: Command mode

    IO1CLR = (0xFFU << 16);    // Clear LCD data pins
    IO1SET = ((unsigned int)cmd << 16);

    IO0SET = EN;                // Enable HIGH
    delay(1);
    IO0CLR = EN;                // Enable LOW

    delay(2);
}

// Send character to LCD
void LCD_Data(unsigned char data)
{
    IO0SET = RS;                // RS = 1: Data mode

    IO1CLR = (0xFFU << 16);    // Clear LCD data pins
    IO1SET = ((unsigned int)data << 16);

    IO0SET = EN;                // Enable HIGH
    delay(1);
    IO0CLR = EN;                // Enable LOW

    delay(2);
}

// Display string on LCD
void LCD_String(char *str)
{
    while(*str)
    {
        LCD_Data(*str);
        str++;
    }
}

// Initialize ADC0 Channel 1
void ADC_Init(void)
{
    PINSEL1 &= ~(3U << 24);     // Clear P0.28 function bits
    PINSEL1 |=  (1U << 24);    // Select AD0.1 function

    AD0CR = (1U << 1) |         // Select ADC channel 1
            (3U << 8) |         // ADC clock divider
            (1U << 21);         // Enable ADC
}

// Read ADC using global data register
unsigned int ADC_Read(void)
{
    unsigned int result;

    AD0CR &= ~(7U << 24);       // Clear START bits
    AD0CR |=  (1U << 24);       // Start conversion immediately

    while(!(AD0GDR & (1U << 31)))
    {
        // Wait for conversion completion
    }

    result = (AD0GDR >> 6) & 0x3FFU;  // Extract 10-bit ADC result

    AD0CR &= ~(7U << 24);       // Stop conversion

    return result;
}

// Main function
int main(void)
{
    unsigned int adc_value;
    unsigned int temperature_x10;
    char display[16];

    LCD_Init();                 // Initialize LCD
    ADC_Init();                 // Initialize ADC

    while(1)
    {
        adc_value = ADC_Read(); // Read LM35 analog value

        // Calculate temperature in tenths of a degree
        // VREF = 3.3V, LM35 output = 10mV per degree C
        temperature_x10 = (adc_value * 3300U) / 1023U;

        LCD_Command(0x80);      // First LCD row
        LCD_String("Temperature:   ");

        LCD_Command(0xC0);      // Second LCD row

        sprintf(display, "%u.%u C       ",
                temperature_x10 / 10,
                temperature_x10 % 10);

        LCD_String(display);

        delay(100);
    }
}
