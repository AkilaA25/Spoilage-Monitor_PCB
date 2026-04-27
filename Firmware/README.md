# Firmware — Test Code

Bring-up firmware for the fridge spoilage monitor PCB. Exercises the on-board buttons and LEDs to confirm the user-interface hardware is wired correctly. **Not** the application firmware — sensor drivers and IoT logic come later.

## How it's programmed

The on-board MSP430FR2355 has no built-in USB programming interface, so an MSP430FR2355 LaunchPad (EVM) is used as the programmer: the LaunchPad's `RST`, `TEST`, and `GND` lines are jumpered over to the matching pads on the PCB (Spy-Bi-Wire). The on-board MCU is powered by the PCB itself, so J5 must be jumpered before flashing (see the main README).

## What the code does

When BTN2 (P2.2, active-low with an external pull-up) is held down, the four LEDs on P6.0–P6.3 light up progressively:

| LED | Pin | Lights up after |
|---|---|---|
| LED1 | P6.0 | immediately |
| LED2 | P6.1 | ~400 ms |
| LED3 | P6.2 | ~800 ms |
| LED4 | P6.3 | ~1.2 s |

Releasing the button clears all LEDs, and the next press starts over from LED1. The watchdog is disabled and the MCU runs at the default ~1 MHz DCO; timing comes from `__delay_cycles(50000)` (~50 ms ticks).

## Build environment

Code Composer Studio 12.8 with `driverlib`. Open the `firmware/` folder as a CCS project and build for the MSP430FR2355.