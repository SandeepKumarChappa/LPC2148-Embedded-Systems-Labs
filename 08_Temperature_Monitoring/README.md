# Practical 08: Temperature Monitoring Using LPC2148

## Aim
To interface a temperature sensor with the LPC2148 microcontroller and monitor temperature using Embedded C.

## Requirements
- LPC2148 microcontroller
- Temperature sensor
- Keil µVision IDE
- Proteus Design Suite
- Embedded C

## Theory
Temperature monitoring is an important application of embedded systems.

A temperature sensor converts temperature into an electrical signal. The LPC2148 can process an analog sensor signal using its built-in 10-bit ADC, provided the sensor produces a suitable analog output.

## Working Principle
1. The temperature sensor generates an analog voltage corresponding to temperature.
2. The LPC2148 ADC converts the analog voltage into a digital value.
3. The microcontroller processes the ADC result.
4. The temperature value can then be displayed or monitored according to the program implementation.

## LPC2148 ADC
- The LPC2148 has a 10-bit ADC.
- ADC conversion transforms an analog input into a digital value.
- The ADC channel and conversion settings depend on the circuit and source code.

## Proteus Circuit
Circuit file: temp monitor.DSN

## Source Code
- temp.c – Embedded C program for temperature monitoring.

## Keil Project
- TEmP_MONlTOR.uvproj – Keil µVision project.

## Expected Result
The system should read the temperature sensor output and process the corresponding temperature value.

## Conclusion
Temperature monitoring using the LPC2148 microcontroller and an interfaced temperature sensor is studied and implemented.
