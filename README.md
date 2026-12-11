# Emulation-of-Controller-Area-Network

## Overview

This project demonstrates a basic **Controller Area Network (CAN)** communication system using Arduino Uno boards and MCP2515 CAN modules.

The system consists of two transmitter nodes and one receiver node. The transmitter nodes send sensor data and status messages through the CAN bus, while the receiver node monitors the bus, receives messages, and processes the data.

The project also demonstrates important CAN communication concepts such as **Remote Transmission Request (RTR)** and **Diagnostic Trouble Codes (DTC)**.

## Objectives

- Understand the basic working principle of the CAN protocol.
- Establish communication between multiple Arduino nodes.
- Transmit and receive data using MCP2515 CAN modules.
- Demonstrate sensor data communication.
- Implement Remote Transmission Request (RTR).
- Demonstrate basic fault detection using Diagnostic Trouble Codes (DTC).

## Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 3 |
| MCP2515 CAN module | 3 |
| DHT11 temperature and humidity sensor | 1 or as configured |
| MQ-4 gas sensor | 1 or as configured |
| CAN bus connecting wires | As required |
| Jumper wires | As required |
| USB cables / power supply | As required |

## Software and Tools

- Arduino IDE
- Embedded C/C++
- SPI library (`SPI.h`)
- MCP2515 CAN library (`mcp2515.h`)
- DHT sensor library (`DHT.h`)
- KiCad (for circuit diagrams)

## System Architecture

The project uses three Arduino nodes:

### 1. Transmitter 1 (T1)
- Reads the configured sensor inputs.
- Prepares CAN messages.
- Transmits data through the MCP2515 module.

### 2. Transmitter 2 (T2)
- Acts as the second CAN transmitter node.
- Sends its assigned data or status messages over the CAN bus.
- Responds to relevant requests when implemented in the sketch.

### 3. Receiver
- Continuously monitors the CAN bus.
- Receives and identifies incoming CAN messages.
- Processes sensor data and status information.
- Handles RTR requests and displays received information.

## Working Principle

1. All Arduino nodes and MCP2515 modules are initialized.
2. The CAN modules are configured for communication (the project design specifies a CAN speed of 500 kbps).
3. The transmitter nodes acquire or prepare their data.
4. The data is converted into CAN messages and transmitted over the shared bus.
5. The receiver reads and processes the incoming messages.
6. When additional information is required, an RTR request can be sent.
7. The requested transmitter responds with the corresponding data frame.
8. If a configured fault condition is detected, a Diagnostic Trouble Code (DTC) can be generated and transmitted.
9. The receiver displays the received sensor values or diagnostic information through the Serial Monitor.

## How to Run the Project

1. Install the Arduino IDE.
2. Install the required MCP2515 and DHT sensor libraries.
3. Connect the Arduino boards, MCP2515 modules, and sensors according to the circuit diagrams.
4. Connect the CANH and CANL lines between the CAN modules.
5. Open `T1.ino` in the first Arduino IDE window and upload it to Transmitter 1.
6. Open `T2.ino` and upload it to Transmitter 2.
7. Open `Receiver.ino` and upload it to the receiver Arduino.
8. Power the nodes and open the Serial Monitor to observe communication.
9. Test normal message transmission, reception, and RTR functionality.

**Important:** Ensure that the CAN speed, oscillator settings, CAN identifiers, SPI connections, and sensor pin assignments in the sketches match the hardware configuration.

## Results

The `Results` folder contains screenshots demonstrating the project operation:

- Transmitter output
- Receiver output
- RTR request and response

These results help demonstrate the communication between the three CAN nodes.

## Applications

- Learning CAN bus communication.
- Understanding multi-node embedded systems.
- Studying automotive communication concepts.
- Demonstrating sensor data transmission.
- Exploring basic diagnostic communication using DTC and RTR.

## Conclusion

This project provides a practical demonstration of CAN bus communication using Arduino Uno boards and MCP2515 CAN modules. It demonstrates how multiple nodes can exchange information over a shared communication bus and introduces concepts such as sensor data transmission, message reception, RTR, and DTC.

The setup serves as a learning platform for understanding the fundamentals of CAN-based embedded communication systems.

## Author

**CAN Bus Emulation Project**

