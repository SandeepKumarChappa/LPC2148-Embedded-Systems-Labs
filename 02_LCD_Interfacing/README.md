# Practical 02: LCD Interfacing Using LPC2148

## 1. Aim

To interface a 16x2 LCD with the LPC2148 ARM7 microcontroller and display characters and messages using Embedded C programming.

## 2. Hardware and Software Requirements

- LPC2148 ARM7 Microcontroller
- 16x2 LCD Display
- Connecting wires
- Current-limiting resistor or contrast adjustment potentiometer, as required by the circuit
- Keil µVision IDE
- Proteus Design Suite

## 3. Theory

An LCD (Liquid Crystal Display) is an electronic display module used to display characters, numbers and messages.

The LPC2148 communicates with the LCD through GPIO pins. A 16x2 LCD can operate in either 4-bit or 8-bit communication mode.

The LCD uses three control signals:

- RS – Register Select
- RW – Read/Write
- EN – Enable

The data pins are used to transfer commands and character data to the LCD.

## 4. Working Principle

1. Configure the required LPC2148 GPIO pins.
2. Initialize the LCD using the required command sequence.
3. Select the command register to send LCD instructions.
4. Configure the display mode and cursor settings.
5. Send character data to display the required message.

## 5. Program

The Embedded C source code is provided in this folder.

## 6. Circuit Diagram

Proteus circuit file: `lcd_2148.DSN`

Circuit screenshots will be added here.

## 7. Simulation

The circuit is designed for simulation using Proteus Design Suite.

Simulation screenshots and observations will be added after verification.

## 8. Expected Result

The 16x2 LCD should successfully display the programmed text or message.

## 9. Files in This Folder

- `lcd.c` – Embedded C source code
- `lcd_2148.DSN` – Proteus circuit design
- `LCD_LPC2148.uvproj` – Keil project configuration
- `README.md` – Practical documentation

## 10. Conclusion

This practical demonstrates LCD interfacing and GPIO-based peripheral communication using the LPC2148 ARM7 microcontroller.

---

**Microcontroller:** LPC2148  
**Language:** Embedded C  
**IDE:** Keil µVision  
**Simulation:** Proteus
