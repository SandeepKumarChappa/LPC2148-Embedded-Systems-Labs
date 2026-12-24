# Practical 04: DAC Interfacing Using LPC2148

## 1. Aim

To interface the Digital-to-Analog Converter (DAC) of the LPC2148 ARM7 microcontroller and generate analog output signals using Embedded C programming.

## 2. Hardware and Software Requirements

- LPC2148 ARM7 Microcontroller
- DAC output circuit
- Oscilloscope or analog output measurement setup
- Connecting wires
- Keil µVision IDE
- Proteus Design Suite

## 3. Theory

A Digital-to-Analog Converter (DAC) converts digital data into a corresponding analog voltage.

The LPC2148 includes an inbuilt 10-bit DAC on its DAC output pin, P0.25 (AOUT). By writing digital values to the DAC register, different analog output voltage levels can be generated.

The 10-bit DAC supports 1024 possible digital levels, ranging from 0 to 1023.

## 4. Working Principle

1. Configure the DAC output pin.
2. Select the required digital value.
3. Write the digital value into the DAC register.
4. The DAC converts the digital value into an analog voltage.
5. Varying the digital value produces different output voltage levels.

## 5. Program

The Embedded C source code is provided in this folder.

## 6. Circuit Diagram

Proteus circuit file: `DAC_LPC2148.DSN`

Circuit screenshots will be added here.

## 7. Simulation

The circuit is designed for simulation using Proteus Design Suite.

Simulation screenshots and observations will be added after verification.

## 8. Expected Result

The DAC should generate an analog output voltage corresponding to the programmed digital input value.

## 9. Files in This Folder

- `*.c` – Embedded C source code
- `DAC_LPC2148.DSN` – Proteus circuit design
- Keil project files – Project configuration, if available
- `README.md` – Practical documentation

## 10. Conclusion

This practical demonstrates digital-to-analog conversion using the inbuilt 10-bit DAC peripheral of the LPC2148 ARM7 microcontroller.

---

**Microcontroller:** LPC2148  
**DAC Resolution:** 10-bit  
**DAC Output Pin:** P0.25 (AOUT)  
**Language:** Embedded C  
**IDE:** Keil µVision  
**Simulation:** Proteus
