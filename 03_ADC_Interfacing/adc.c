
#include <LPC214x.h>          // LPC2148 register definitions

#define LCD_DATA_MASK (0xFFU << 16)  // LCD data pins P1.16-P1.23
#define RS (1U << 8)                 // LCD RS connected to P0.8
#define EN (1U << 9)                 // LCD Enable connected to P0.9

unsigned int adc_value;              // Stores 10-bit ADC result
unsigned int voltage_mv;             // Stores voltage in millivolts

// Generate software delay
void delay(unsigned int count)
{
    unsigned int i, j;

    for(i = 0; i < count; i++)
        for(j = 0; j < 6000; j++);
}

// Send command to LCD
void lcd_command(unsigned char cmd)
{
    IO1CLR = LCD_DATA_MASK;          // Clear previous LCD data

    IO1SET = ((unsigned int)cmd << 16) & LCD_DATA_MASK;
                                      // Put command on data pins

    IO0CLR = RS;                     // RS = 0: Command mode

    IO0SET = EN;                     // Enable HIGH
    delay(1);
    IO0CLR = EN;                     // Enable LOW
    delay(2);
}

// Send character to LCD
void lcd_data(unsigned char data)
{
    IO1CLR = LCD_DATA_MASK;          // Clear previous LCD data

    IO1SET = ((unsigned int)data << 16) & LCD_DATA_MASK;
                                      // Put character on data pins

    IO0SET = RS;                     // RS = 1: Data mode

    IO0SET = EN;                     // Enable HIGH
    delay(1);
    IO0CLR = EN;                     // Enable LOW
    delay(2);
}

// Display a string on LCD
void lcd_string(char *str)
{
    while(*str)
        lcd_data(*str++);
}

// Initialize 16x2 LCD
void lcd_init(void)
{
    delay(20);

    lcd_command(0x38);               // 8-bit, 2-line LCD mode
    lcd_command(0x0C);               // Display ON, cursor OFF
    lcd_command(0x06);               // Cursor moves right
    lcd_command(0x01);               // Clear LCD

    delay(5);
}

// Initialize ADC0
void ADC_Init(void)
{
    PINSEL1 &= ~(3U << 24);          // Clear function selection for P0.28
    PINSEL1 |=  (1U << 24);          // Select AD0.1 function on P0.28

    AD0CR = (1U << 1) |              // Select ADC channel 1
            (14U << 8) |             // ADC clock divider
            (1U << 21);              // Enable ADC
}

// Read analog input from ADC
unsigned int ADC_Read(void)
{
    unsigned int result;

    AD0CR &= ~(7U << 24);            // Clear previous START bits
    AD0CR |= (1U << 24);             // Start conversion immediately

    while((AD0GDR & (1U << 31)) == 0);
                                      // Wait until conversion completes

    result = (AD0GDR >> 6) & 0x3FF;  // Extract 10-bit ADC result

    return result;                  // Return digital value
}

// Display an integer on LCD
void lcd_number(unsigned int num)
{
    char digits[5];
    int i = 0;

    if(num == 0)
    {
        lcd_data('0');
        return;
    }

    while(num > 0 && i < 5)
    {
        digits[i++] = (num % 10) + '0';
        num = num / 10;
    }

    while(i > 0)
        lcd_data(digits[--i]);
}

// Display voltage in the format X.XXV
void lcd_voltage(unsigned int mv)
{
    lcd_data((mv / 1000) + '0');     // Display whole volts
    lcd_data('.');                  // Decimal point

    lcd_data(((mv % 1000) / 100) + '0'); // Tenths digit
    lcd_data(((mv % 100) / 10) + '0');   // Hundredths digit

    lcd_data('V');                  // Voltage unit
}

// Main program
int main(void)
{
    // Configure LCD pins as GPIO outputs
    PINSEL0 &= ~((3U << 16) | (3U << 18));

    PINSEL2 = 0x00000000;            // Configure Port 1 GPIO function

    IO0DIR |= RS | EN;               // Set RS and EN as outputs
    IO1DIR |= LCD_DATA_MASK;         // Set LCD data pins as outputs

    IO0CLR = RS | EN;
    IO1CLR = LCD_DATA_MASK;

    lcd_init();                      // Initialize LCD
    ADC_Init();                      // Initialize ADC

    while(1)
    {
        adc_value = ADC_Read();      // Read ADC digital value

        voltage_mv = (adc_value * 3300U) / 1023U;
                                      // Convert ADC value to millivolts

        lcd_command(0x80);           // Move to first LCD row
        lcd_string("ADC: ");         // Display ADC label
        lcd_number(adc_value);       // Display ADC reading
        lcd_string("   ");           // Clear leftover characters

        lcd_command(0xC0);           // Move to second LCD row
        lcd_string("Voltage: ");     // Display voltage label
        lcd_voltage(voltage_mv);     // Display calculated voltage

        delay(10);                   // Small delay before next reading
    }
}
