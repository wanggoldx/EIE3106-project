# Demo 1: IR Remote Controlled Robot Car

## Overview

This demo implements a robot car controlled via serial commands (originally from IR remote, but wired input). The robot responds to character commands to move in different directions and control an LED indicator.

## What the Code Does

- Receives control commands via USART2 (115200 baud)
- Controls two DC motors using TIM1 PWM for differential drive
- Uses SPI1 for communication (with shift register for LED display)
- Controls an LED on PB6 for status indication
- Sends received characters to USART3 for debugging/echo

## Control Commands (via USART2)

| Character | Action |
|-----------|--------|
| `u` | Move Forward |
| `d` | Move Backward |
| `l` | Turn Left |
| `r` | Turn Right |
| `o` | Toggle LED (PB6) |

## Key Functions

- `USART2_init()`: Initializes USART2 at 115200 baud for receiving commands
- `USART3_init()`: Initializes USART3 at 9600 baud for debugging output
- `USART2_IRQHandler()`: Processes incoming commands and sets PWM mode
- Main loop: Sends data via SPI and executes motor control based on PWMmode

## Hardware Configuration

- **USART2**: PA2 (TX), PA3 (RX) - Command input
- **USART3**: PB10 (TX), PB11 (RX) - Debug output
- **SPI1**: PA5 (SCK), PA4 (NSS), PA7 (MOSI) - LED/display
- **TIM1 PWM**: PA8 (Left wheel), PA9/PA13 (Right wheel)
- **LED**: PB6

## Dependencies

- STM32F10x Standard Peripheral Library
- TIM1 for motor PWM control
- SPI1 for display communication
- USART2/USART3 for serial communication

## How to Run

1. **Build**: Open `Demo1_remote_roborCar.uvprojx` in Keil MDK and build
2. **Flash**: Program `Demo1_remote_roborCar.hex` to STM32
3. **Connect**: Connect serial adapter to USART2 (PA2/PA3)
4. **Operate**: Send characters via serial terminal to control robot

## Source File

- `Demo1_robotCar.c` - Main application source code

## Differences from Other Demo1 Variants

- **Demo1 (Ultrasound)**: Uses HC-SR04 for distance measurement, not motor control
- **Demo1 (Joystick)**: Reads analog joystick inputs and buttons, sends commands

This demo provides the base motor control framework that the other variants build upon.