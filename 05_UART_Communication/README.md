# Practical 05: UART Communication Using LPC2148

## 1. Aim

To implement serial communication using the UART peripheral of the LPC2148 ARM7 microcontroller with Embedded C programming.

## 2. Hardware and Software Requirements

- LPC2148 ARM7 Microcontroller
- UART communication interface
- Serial terminal (if used)
- Connecting wires
- Keil µVision IDE
- Proteus Design Suite

## 3. Theory

UART (Universal Asynchronous Receiver/Transmitter) is a serial communication protocol used to transmit and receive data between devices.

The LPC2148 provides two UART interfaces: UART0 and UART1.

UART communication uses transmit (TX) and receive (RX) signals. Both devices must use compatible communication settings such as baud rate, data bits, parity and stop bits.

## 4. Working Principle

1. Configure the UART pins using the appropriate pin selection settings.
2. Set the required baud rate.
3. Configure the UART frame format.
4. Enable the transmitter and receiver.
5. Transmit or receive serial data.
6. Verify the communication through the connected terminal or simulation.

## 5. Program

The Embedded C source code is provided in this folder.

## 6. Circuit Diagram

Proteus circuit file: `UART.DSN`

Circuit screenshots will be added here.

## 7. Simulation

The circuit is designed for simulation using Proteus Design Suite.

Simulation screenshots and observations will be added after verification.

## 8. Expected Result

The LPC2148 should successfully transmit and/or receive serial data through the configured UART interface.

## 9. Files in This Folder

- `*.c` – Embedded C source code
- `UART.DSN` – Proteus circuit design
- Keil project files – Project configuration, if available
- `README.md` – Practical documentation

## 10. Conclusion

This practical demonstrates asynchronous serial communication using the UART peripheral of the LPC2148 ARM7 microcontroller.

---

**Microcontroller:** LPC2148  
**Language:** Embedded C  
**IDE:** Keil µVision  
**Simulation:** Proteus
