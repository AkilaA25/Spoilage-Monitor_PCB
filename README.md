# Fridge Spoilage Monitor

PCB and firmware for a battery-powered device that detects when food in a refrigerator is starting to spoil. It measures volatile organic compounds (VOCs) and CO₂ using two digital sensors and reports status via on-board LEDs and an optional plug-in IoT module that bridges to a phone.

## Repo layout

- `hardware/` — KiCad 9 project (schematics, PCB layout, BOM)
- `firmware/` — Test firmware for the on-board MSP430FR2355 in Code Composer Studio 12.8. See [`firmware/README.md`](firmware/README.md) for what the code does.

## System overview

| Block | Part(s) | Role |
|---|---|---|
| Power input | J1 | Battery connector (raw battery in) |
| Power switch | SW1 | SPDT slide switch, system on/off |
| Buck-boost regulator | LT1935ES5 (U1) | Generates regulated 3.3 V from the battery |
| Power-rail jumper | **J5** | **Must be shorted** — connects regulator output to the rest of the board |
| Microcontroller | MSP430FR2355 (U3) | Reads sensors, drives the UI, talks to the IoT module |
| VOC / humidity / temp sensor | BME680 (U2) | I²C, detects gases from spoiling food |
| CO₂ sensor | SCD40 (U4) | I²C, detects respiration / decay CO₂ |
| IoT module header | J14 (2×5) | Plug-in module for phone/cloud connectivity over UART |
| User interface | SW2, SW3 | 2 push buttons on P2.2 / P2.3 |
| Status output | D3–D6 | 4 LEDs on P6.0–P6.3 |
| Test points | J2, J3, J4, J6, J7, TP1–TP4 | Probe points for power rails and the I²C bus |

Both sensors share a single I²C bus, with R9/R10 (4.7 kΩ) pulling SDA and SCL up to the 3.3 V rail.

## Important assembly note — J5 jumper

J5 is a 2-pin header sitting in series between the regulator output and the system 3.3 V rail. It is **not** populated by default and **must be shorted with a jumper shunt** before the MSP430, sensors, or anything else downstream will receive power. If the board powers up with no signs of life, check J5 first.

Pulling the shunt off is also useful for current measurement: put an ammeter across the two pins to read total system current.

## Programming the on-board MSP430

The board does not have a USB-to-Spy-Bi-Wire bridge of its own. To flash it, use an MSP430FR2355 LaunchPad as an external programmer: wire the LaunchPad's `RST`, `TEST`, and `GND` over to the matching pads on the PCB. The on-board MCU is powered by the PCB (so make sure J5 is jumpered first). See [`firmware/README.md`](firmware/README.md) for more.

## Tools

- KiCad 9 — schematic and PCB
- Code Composer Studio 12.8 — firmware

## Status

PCB design is complete. Firmware is currently a hardware bring-up test (button → progressive LED check). Sensor drivers and IoT integration are next.