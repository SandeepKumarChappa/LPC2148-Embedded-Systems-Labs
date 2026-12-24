# Practical 01: LED Interfacing Using LPC2148

## Aim
To interface an LED with the LPC2148 microcontroller and control it using Embedded C.

## Requirements
- LPC2148 microcontroller
- LED
- Current-limiting resistor
- Keil µVision IDE
- Proteus Design Suite

## Theory
An LED (Light Emitting Diode) is an electronic component that emits light when current flows through it in the forward direction.

The LPC2148 uses its GPIO pins to control external devices such as LEDs.

## Working Principle
1. Configure the selected GPIO pin as an output.
2. Set the GPIO pin HIGH or LOW.
3. The LED turns ON or OFF depending on the circuit connection.
4. Repeated output changes can be used to blink the LED.

## Proteus Circuit
Circuit file: led.DSN

## Source Code
- LED.c – Embedded C program for LED interfacing.

## Keil Project
- LED.uvproj – Keil µVision project.

## Expected Result
The LED should turn ON and OFF according to the program execution.

## Conclusion
LED interfacing with the LPC2148 microcontroller is studied and implemented using Embedded C.
