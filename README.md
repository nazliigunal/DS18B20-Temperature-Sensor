# DS18B20 Temperature Sensor – 1-Wire Communication with Arduino

## About the Project
This project demonstrates how to communicate with a DS18B20 digital temperature sensor using the 1-Wire communication protocol and Arduino.

The communication protocol is implemented manually without using an external sensor library. Arduino controls the data pin to send commands, read sensor responses, and measure temperature.

## Features
- Manual implementation of the 1-Wire communication protocol.
- Sending logic 0 and logic 1 bits.
- Sending and receiving 8-bit data.
- Sensor reset and presence detection.
- Reading temperature data from the DS18B20 sensor.
- Converting raw 16-bit temperature data into Celsius.
- Displaying temperature values through the Serial Monitor.
- Detecting sensor connection errors.

## Hardware Requirements
- Arduino Uno
- DS18B20 Temperature Sensor
- 4.7kΩ Pull-up Resistor
- Jumper Wires
- Breadboard

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| DS18B20 DATA | Digital Pin 2 |
| DS18B20 VCC | 5V |
| DS18B20 GND | GND |

A 4.7kΩ pull-up resistor is connected between DATA and VCC.

## 1-Wire Communication Functions

| Function | Description |
|---|---|
| `write_0()` | Sends logic 0 to the sensor. |
| `write_1()` | Sends logic 1 to the sensor. |
| `write_byte()` | Sends an 8-bit data value. |
| `reset_sensor()` | Resets the sensor and checks its presence. |
| `read_bit()` | Reads one bit from the sensor. |
| `read_byte()` | Reads 8 bits from the sensor. |
| `sicaklik_oku()` | Reads and converts temperature data. |

## DS18B20 Commands
- **0xCC – Skip ROM:** Skips individual device addressing.
- **0x44 – Convert T:** Starts temperature conversion.
- **0xBE – Read Scratchpad:** Reads temperature data from the sensor's scratchpad memory.

## Temperature Calculation
The DS18B20 provides temperature data as a 16-bit value.

The code combines the low and high bytes:

```cpp
int raw = (high << 8) | low;
```

The raw value is converted into Celsius:

```cpp
return (int16_t)raw / 16.0;
```

## Technologies
- Arduino
- Embedded C/C++
- 1-Wire Communication Protocol
- DS18B20 Digital Temperature Sensor

## Purpose
The main purpose of this project is to understand the timing-based 1-Wire communication protocol and learn how to communicate directly with a digital temperature sensor at the bit and byte levels.

## Learning Outcomes
- Understanding the 1-Wire communication protocol.
- Learning bit-level data transmission and reception.
- Using digital input/output operations.
- Understanding timing requirements in embedded systems.
- Reading and processing 16-bit sensor data.
- Implementing sensor communication without external libraries.
