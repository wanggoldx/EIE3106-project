# Demo 2: Line Tracking Robot Car

## Overview

This demo implements an autonomous line-following robot car. The robot uses infrared (IR) reflective sensors to detect a line on the floor and follows it using a feedback control algorithm.

## What the Code Does

- Reads sensor data from 8-channel IR reflective sensor array via SPI
- Determines line position based on which sensors detect the line
- Implements differential steering - left/right wheels controlled independently
- Uses state machine for turn decisions based on sensor patterns
- Outputs motor control via TIM1 PWM channels

## Key Code Functions

- `readFloor()`: Initiates SPI communication to read floor sensors
- `SPI1_IRQHandler()`: Processes received sensor data
- `Tim1_init()`: Initializes TIM1 for PWM motor control
- Main loop: Reads sensors, determines steering, applies PWM to motors

## Hardware Requirements

- STM32F103RB microcontroller
- 8-channel IR reflective sensor array (via shift register)
- DC motors with motor driver IC
- Robot car chassis

## Dependencies

- STM32F10x Standard Peripheral Library
- SPI communication for sensor reading
- TIM1 for PWM motor control
- USART for debugging output

## How to Run

1. **Build**: Open `Demo2_line_tracking.uvprojx` in Keil MDK and build
2. **Flash**: Program the hex file to STM32
3. **Setup**: Place robot on a track with black line on white surface
4. **Operate**: Robot will autonomously follow the line

## Key Observations from Code Analysis

- Uses SPI master mode to read 8 sensors via shift register
- Sensor values stored in bit field - each bit represents one sensor
- PWM values control motor speed (0-200 range)
- State-based navigation: straight, turn left, turn right
- Uses USART3 (9600 baud) for debugging sensor readings

## Sensor Logic

```
Bit 0: Leftmost sensor
Bit 7: Rightmost sensor
Value 1 = Line detected (dark surface)
Value 0 = No line (light surface)
```

## Motor Control

- `TIM_SetCompare1(TIM1, value)` - Left wheel PWM (PA8)
- `TIM_SetCompare2(TIM1, value)` - Right wheel PWM (PB13)

## Differences from Other Demos

This demo implements **autonomous line following** - no human input required:
- **Demo1 (Remote/IR)**: Manual control via IR remote
- **Demo1 (Joystick)**: Manual control via analog joystick
- **Demo1 (Ultrasound)**: Autonomous obstacle detection
- **Demo3**: More complex state machine with path tracking
- **Demo4**: Advanced line tracking with obstacle avoidance