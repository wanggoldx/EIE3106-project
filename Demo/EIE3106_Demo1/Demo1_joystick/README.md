# Demo 1: Joystick and Button Input Controller

## Overview

This demo reads analog joystick positions and button inputs, then sends corresponding control characters via serial ports. It demonstrates ADC acquisition with DMA and GPIO button reading.

## What the Code Does

- Reads 3 analog channels from joystick using ADC1 with DMA
- Reads 5 digital buttons (PB5, PB6, PB8, PB9, PB13) with internal pull-up
- Sends control characters via USART1 and USART3 based on inputs
- Controls 8 LEDs (PC13 + PA0-PA6) for visual feedback
- Uses continuous ADC conversion mode with DMA transfer

## Input Mappings

### Analog Joystick (ADC Channels)

| Channel | ADC Pin | Threshold | Output Character |
|---------|---------|-----------|------------------|
| ADC0 | PB0 (Channel 8) | ≥4000 | 'r' (right) |
| ADC0 | PB0 (Channel 8) | ≤800 | 'l' (left) |
| ADC1 | PB1 (Channel 9) | ≥4000 | 'u' (up/forward) |
| ADC1 | PB1 (Channel 9) | ≤800 | 'd' (down/backward) |
| ADC2 | PA7 (Channel 7) | (available) | - |

### Digital Buttons

| Button | GPIO Pin | Character |
|--------|----------|-----------|
| Up | PB5 | 'u' |
| Down | PB9 | 'd' |
| Left | PB8 | 'l' |
| Right | PB6 | 'r' |
| Middle/OK | PB13 | 'm' |

## Key Functions

- `USART1_init()` / `USART3_init()`: Serial communication setup
- `ADC configuration`: DMA-based continuous conversion
- Main loop: Polls buttons and checks ADC thresholds
- `LED(uint32_t ms)`: Sequential LED animation for feedback

## Hardware Configuration

- **ADC Inputs**: 
  - PA7 (Channel 7) - Joystick Y-axis
  - PB0 (Channel 8) - Joystick X-axis
  - PB1 (Channel 9) - Additional analog input
- **Button Inputs**: PB5, PB6, PB8, PB9, PB13 (with internal pull-up)
- **LED Outputs**: PC13, PA0-PA7
- **USART1**: PA9 (TX), PA10 (RX) - 9600 baud
- **USART3**: PB10 (TX), PB11 (RX) - 115200 baud

## ADC Configuration

- ADC clock: PCLK2/6 = 12MHz
- Scan mode enabled (3 channels)
- Continuous conversion mode
- DMA circular mode for auto data transfer
- Sample time: 239.5 cycles per channel

## Dependencies

- STM32F10x Standard Peripheral Library
- ADC1 with DMA for analog reading
- USART1/USART3 for serial output
- GPIO for button inputs and LED outputs

## How to Run

1. **Build**: Open project in Keil MDK and build
2. **Flash**: Program hex file to STM32
3. **Connect**: 
   - Joystick X to PB0, Y to PB1 (or PA7)
   - Buttons to PB5, PB6, PB8, PB9, PB13
4. **Observe**: Characters sent via USART1/USART3 based on input

## Source File

- `get_input_remote_control.c` - Main application source code

## Output

The code sends characters via serial when:
- Button is pressed (connected to GND)
- Joystick pushed past threshold in any direction

This demo provides input processing that can be connected to motor control code (like Demo1_remote) for a complete joystick-controlled robot system.

## Differences from Other Demo1 Variants

- **Demo1 (Remote)**: Receives commands via serial, controls motors directly
- **Demo1 (Ultrasound)**: Measures distance, no input processing

This demo is the **input side** - it reads controls and outputs commands. Combined with the remote motor control code, it creates a complete joystick-controlled robot car.