# Practical 07: I2C Master-Slave Communication Using LPC2148

## Aim
To implement I2C communication between master and slave devices using the LPC2148 microcontroller.

## Requirements
- LPC2148 microcontroller
- Keil µVision IDE
- Proteus Design Suite
- Embedded C

## Theory
I2C (Inter-Integrated Circuit) is a synchronous serial communication protocol that allows multiple devices to communicate using two signal lines.

I2C uses two main signals:

1. SDA – Serial Data
2. SCL – Serial Clock

## Master-Slave Communication

### I2C Master
- Initiates communication.
- Generates the clock signal.
- Sends the slave address.
- Reads data from or writes data to the slave.

### I2C Slave
- Responds to its assigned address.
- Receives or transmits data as requested by the master.
- Communicates using SDA and SCL lines.

## Working Principle
1. The master generates a START condition.
2. The master transmits the slave address.
3. The addressed slave responds with an acknowledgement.
4. Data is transferred between master and slave.
5. The master generates a STOP condition.

## LPC2148 I2C Interface
The LPC2148 provides I2C hardware interfaces for serial communication. Pin configuration and peripheral settings depend on the selected interface.

## Proteus Circuit
Circuit file: i2c.DSN

## Source Code
- master.c – I2C master program.
- i2c slave.c – I2C slave program.

## Keil Projects
- i2c_master.uvproj – Master project.
- i2c_slave.uvproj – Slave project.

## Expected Result
Successful data communication between I2C master and slave devices.

## Conclusion
I2C master-slave communication using the LPC2148 microcontroller is implemented and studied.
