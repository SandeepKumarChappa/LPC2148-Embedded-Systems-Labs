
#include <LPC214x.h>

// Button connections
#define BUTTON1 (1U << 10)     // P0.10
#define BUTTON2 (1U << 11)     // P0.11

// Software delay
void delay(unsigned int count)
{
    volatile unsigned int i;

    for(i = 0; i < count; i++);
}

// Initialize DAC
void DAC_Init(void)
{
    PINSEL1 &= ~(3U << 18);
    PINSEL1 |=  (2U << 18);    // DAC function on P0.25

    DACR = 0;
}

// Write 10-bit value to DAC
void DAC_Write(unsigned int value)
{
    DACR = (value & 0x3FFU) << 6;
}

// Initialize buttons as GPIO inputs
void Button_Init(void)
{
    PINSEL0 &= ~((3U << 20) | (3U << 22));

    IO0DIR &= ~(BUTTON1 | BUTTON2);
}

// Read button selection
unsigned int Read_Selection(void)
{
    unsigned int buttons;

    buttons = IO0PIN;

    buttons = (~buttons >> 10) & 0x03U;

    return buttons;
}

// Generate square wave
void Square_Wave(void)
{
    DAC_Write(1023);
    delay(50000);

    DAC_Write(0);
    delay(50000);
}

// Generate triangular wave
void Triangle_Wave(void)
{
    unsigned int i;

    for(i = 0; i <= 1023; i += 4)
    {
        DAC_Write(i);
        delay(100);
    }

    for(i = 1023; i >= 4; i -= 4)
    {
        DAC_Write(i);
        delay(100);
    }

    DAC_Write(0);
}

// Generate sawtooth wave
void Sawtooth_Wave(void)
{
    unsigned int i;

    for(i = 0; i <= 1023; i += 3)
    {
        DAC_Write(i);
        delay(100);
    }

    DAC_Write(0);
    delay(100);
}

// Sine wave lookup table
unsigned int sine_table[32] =
{
    512, 612, 707, 791, 866, 927, 974, 1003,
    1023, 1003, 974, 927, 866, 791, 707, 612,
    512, 412, 317, 233, 158, 97, 50, 21,
    0, 21, 50, 97, 158, 233, 317, 412
};

// Generate sine wave
void Sine_Wave(void)
{
    unsigned int i;

    for(i = 0; i < 32; i++)
    {
        DAC_Write(sine_table[i]);
        delay(100);
    }
}

// Main function
int main(void)
{
    unsigned int selection;

    DAC_Init();
    Button_Init();

    while(1)
    {
        selection = Read_Selection();

        switch(selection)
        {
            case 0:             // 00 - Square wave
                Square_Wave();
                break;
	
            case 1:             // 01 - Triangular wave
                Triangle_Wave();
                break;

            case 2:             // 10 - Sawtooth wave
                Sawtooth_Wave();
                break;

            case 3:             // 11 - Sine wave
                Sine_Wave();
                break;

            default:
                DAC_Write(0);
                break;
        }
    }
}
