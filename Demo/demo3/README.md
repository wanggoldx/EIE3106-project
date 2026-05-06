# Demo 3: Ultrasound Obstacle Avoidance with Line Following

## Overview

This demo implements an advanced robot car that combines ultrasonic distance sensing with line tracking. The robot can follow a predefined path and detect/avoid obstacles using an HC-SR04 ultrasonic sensor.

## What the Code Does

- Uses SPI2 to read 8-channel IR sensor array for line detection
- Implements PID control for motor speed regulation
- Uses state machine-based path navigation (anti-clockwise and clockwise patterns)
- Integrates ultrasonic distance sensor for obstacle detection
- Implements wheel speed measurement via encoder interrupts

## Key Code Functions

- `SPI2_IRQHandler()`: Reads sensor data from IR array
- `Move(int L, int R)`: Controls left/right motor speeds
- `antiC_follow_Line()` / `C_follow_Line()`: Line following logic
- `antiC_update_Status()` / `C_update_Status()`: Path progression tracking
- `startGettingDistance()`: Triggers ultrasonic sensor
- PID functions: `L_PID()` and `R_PID()` for motor control (currently not active)

## State Machine

The robot follows a multi-state path:
- States 0-4: Anti-clockwise path (A→B→C→D→A pattern)
- States 5-6: Transition segments
- States 7-12: Return path
- States 13+: Clockwise follow mode

## Hardware Requirements

- STM32F103C8 microcontroller
- HC-SR04 ultrasonic sensor
- 8-channel IR reflective sensor array
- DC motors with encoder (for PID feedback)
- Robot car chassis

## Dependencies

- STM32F10x Standard Peripheral Library
- SPI2 for sensor reading
- TIM2, TIM3, TIM4 for motor control and encoder
- SysTick for timing

## How to Run

1. **Build**: Open `demo3.uvprojx` in Keil MDK and build
2. **Flash**: Program `demo3.hex` to STM32
3. **Setup**: Place robot on track with black line
4. **Operate**: Robot follows path autonomously

## Key Observations from Code Analysis

- Uses SPI2 in master mode with interrupt-based reading
- TIM3 for PWM motor control (4 channels)
- TIM2/TIM4 for wheel encoder input capture
- Status counter tracks path progression
- Sensor values: 1=white, 0=black (inverted from typical)

## Differences from Other Demos

This demo is more complex than Demo2 with **multiple operating modes**:
- **Demo1 variants**: Manual control (IR, joystick, ultrasound trigger)
- **Demo2**: Simple line following with basic state logic
- **Demo4**: Similar complexity but with different path patterns

This demo includes:
- PID control (currently disabled - Kp, Ki, Kd = 0)
- Wheel encoder integration
- Multiple path patterns (anti-clockwise and clockwise)
- Ultrasonic obstacle detection at specific path points