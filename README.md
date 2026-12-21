# STM32 Embedded Weather Station

An embedded weather station written in **C on an STM32 NUCLEO-C031C6**. It measures **temperature and pressure** with a **BMP180** sensor and **ambient light** with a **photoresistor (LDR)**, shows the values on a **16×2 I2C LCD**, and triggers a **warning LED and a buzzer** when the light level crosses a threshold. A **push button on an external interrupt** switches the station on.

Tutored project, 2nd year Mechatronics Engineering, **ENICarthage** (2025–2026). Configured with **STM32CubeMX**, coded in **STM32CubeIDE** and **simulated on Wokwi**.

▶️ **Try the simulation:** [wokwi.com/projects/463023528000210945](https://wokwi.com/projects/463023528000210945)

![Wokwi simulation](docs/wokwi_simulation.png)
<!-- TODO: add a screenshot of the Wokwi simulation (docs/wokwi_simulation.png) -->

## How it works

```
BMP180 (I2C) ──► temperature, pressure ─┐
LDR (ADC 12-bit) ──► light level ───────┼─► STM32C031C6 ─► LCD 16×2 (I2C)
Button PC13 (EXTI) ──► "System ON" ─────┘        │          line 1: 25.4C 1013hPa
                                                  │          line 2: LDR:xxxx NORMAL / ALERTE
                                                  └─► light alarm: warning LED (PA6) + buzzer (PA10)
```

Every 500 ms the main loop reads the BMP180 and the LDR, updates the alarm outputs and refreshes the LCD. When the LDR reading falls below the threshold (`1110` on the 12-bit ADC), the LED and the buzzer turn on and the LCD shows **ALERTE**.

## Hardware & pinout

| Component | Role | STM32 pin |
|---|---|---|
| NUCLEO-C031C6 | microcontroller board | — |
| BMP180 | temperature + pressure | I2C1: PB8 (SCL), PB9 (SDA) |
| LCD 1602 + PCF8574 backpack (0x27) | display | I2C1: PB8 / PB9 (shared bus) |
| Photoresistor (LDR) | ambient light | ADC1_IN0: PA0 |
| Push button | external interrupt | PC13 (EXTI, falling edge) |
| Warning LED | visual alarm | PA6 |
| Buzzer | audible alarm | PA10 |

The full wiring is in [`wokwi/diagram.json`](wokwi/diagram.json).

## Code

| File | Role |
|---|---|
| `Core/Src/main.c` | initialisation, main loop, alarm logic, LCD formatting, button interrupt callback, LDR reading |
| `Core/Src/BMP180.c` / `Core/Inc/BMP180.h` | BMP180 reading over I2C |
| `Core/Src/lcd.c` / `Core/Inc/lcd.h` | 16×2 LCD driver over I2C (PCF8574, 4-bit mode, backlight control) |
| `Core/Inc/main.h` | project header |
| `PROJET2.ioc` | STM32CubeMX configuration (pins, I2C, ADC, EXTI) |
| `wokwi/diagram.json` | Wokwi wiring diagram |

**Note:** the BMP180 reading is simplified for the Wokwi simulation. It reads the raw registers and falls back to default values if the sensor does not answer. It does not apply the factory calibration coefficients, so it would need the full compensation algorithm on real hardware.

## Build & run

1. Open `PROJET2.ioc` in **STM32CubeIDE** and generate the code (this recreates the HAL drivers and startup files).
2. Build: the firmware `.elf` is created in `Debug/`.
3. Flash it to a NUCLEO-C031C6, or load the `.elf` into the **Wokwi** project to simulate it.

## Interrupt design and next steps

The design (see the technical report) uses **two interrupts with different priorities**: the push button (EXTI, medium priority) starts a measurement campaign, and the light alarm has the **highest priority** so that it can pre-empt everything else.

In the current code, the button is handled by an **EXTI interrupt**, while the light threshold is checked in the main loop. A natural next step is to move the alarm to the **ADC analog watchdog interrupt** with the highest NVIC priority, and to add the full BMP180 calibration.

## What I learned

- Configuring an STM32 with **CubeMX**: I2C, ADC, GPIO, EXTI and NVIC
- Sharing **one I2C bus** between two devices (sensor + LCD backpack)
- Writing an **I2C LCD driver** (PCF8574, 4-bit mode)
- Designing **interrupt priorities** for an alarm system
- Validating firmware in **simulation (Wokwi)** before using real hardware

---
Author: **Nesrine Selmi**, Mechatronics Engineering, ENICarthage · [LinkedIn](https://linkedin.com/in/nesrineselmi)
