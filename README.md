# STM32 Embedded Weather Station

An embedded weather station written in **C on an STM32**. It reads a **BMP180** pressure/temperature sensor over **I2C** and an **LDR** light sensor through the **ADC**, shows the values on an **LCD**, and raises **LED/buzzer alerts**, using **nested (prioritised) interrupts**.

![Photo](media/setup.jpg)
<!-- TODO: add a photo of the board + wiring, and a short video of an alert -->

## Features

- BMP180 sensor over **I2C** (temperature, pressure)
- LDR light sensor through the **ADC**
- LCD display of live measurements
- Threshold **alerts** with LED and buzzer
- **Nested interrupts** with priorities, so time-critical events are handled first

## Hardware

- STM32 board <!-- TODO: exact board name, e.g. NUCLEO-xxx -->
- BMP180 sensor, LDR, LCD, LED, buzzer

## Wiring

<!-- TODO: add a wiring table or diagram -->
| Component | STM32 pin |
|---|---|
| BMP180 SDA / SCL | … |
| LDR | ADC … |
| LCD | … |

## Build

Open the project in **STM32CubeIDE**, build, and flash to the board.

## Code structure

<!-- TODO: point to your main files -->
- `Core/Src/main.c`: main loop and initialisation
- interrupt handlers and sensor drivers

---
Author: **Nesrine Selmi**, Mechatronics Engineering, ENICarthage · [LinkedIn](https://linkedin.com/in/nesrineselmi)
