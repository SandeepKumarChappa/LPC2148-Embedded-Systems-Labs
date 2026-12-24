# Practical 03: ADC Interfacing Using LPC2148

## 1. Aim

To interface the Analog-to-Digital Converter (ADC) of the LPC2148 ARM7 microcontroller and read analog input signals using Embedded C programming.

## 2. Hardware and Software Requirements

- LPC2148 ARM7 Microcontroller
- Analog input source
- Connecting wires
- Keil µVision IDE
- Proteus Design Suite

## 3. Theory

An Analog-to-Digital Converter (ADC) converts an analog voltage into a corresponding digital value.

The LPC2148 microcontroller contains an inbuilt 10-bit ADC. It is used to measure analog signals from sensors and other external devices.

A 10-bit ADC provides 1024 possible digital output levels, ranging from 0 to 1023.

## 4. Working Principle

1. Configure the selected ADC pin as an analog input.
2. Select the required ADC channel.
3. Configure the ADC control register and conversion settings.
4. Start the analog-to-digital conversion.
5. Wait until the conversion is complete.
6. Read the converted digital value from the ADC data register.
7. Process the digital value according to the application.

## 5. Program

The Embedded C source code is provided in this folder.

## 6. Circuit Diagram

Proteus circuit file: `ADC_LPC2148.DSN`

Circuit screenshots will be added here.

## 7. Simulation

The circuit is designed for simulation using Proteus Design Suite.

Simulation screenshots and observations will be added after verification.

## 8. Expected Result

The ADC should convert the applied analog input voltage into a corresponding 10-bit digital value.

## 9. Files in This Folder

- `*.c` – Embedded C source code
- `ADC_LPC2148.DSN` – Proteus circuit design
- Keil project files – Project configuration, if available
- `README.md` – Practical documentation

## 10. Conclusion

This practical demonstrates analog-to-digital conversion using the inbuilt 10-bit ADC peripheral of the LPC2148 ARM7 microcontroller.

---

**Microcontroller:** LPC2148  
**ADC Resolution:** 10-bit  
**Language:** Embedded C  
**IDE:** Keil µVision  
**Simulation:** Proteus
