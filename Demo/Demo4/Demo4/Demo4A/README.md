# Demo 4A: Advanced Line Tracking with Obstacle Detection

## Overview

This demo implements an advanced line-tracking robot car with integrated ultrasonic distance sensing. It combines line following with obstacle detection to navigate complex paths autonomously.

## What the Code Does

- Reads 8-channel IR sensor array via SPI for line detection
- Uses state machine for complex path navigation (countblack counter)
- Integrates HC-SR04 ultrasonic sensor for distance measurement
- Controls motors via TIM1 PWM with differential drive
- Implements LED display via shift register for debugging

## Key Code Functions

- `readFloor()`: Initiates SPI communication to read floor sensors
- `LED8(unsigned char ch)`: Displays sensor values on 8-LED output
- `TIM1_CC_IRQHandler()`: Handles ultrasonic echo for distance calculation
- `startGettingDistance()`: Triggers ultrasonic sensor pulse
- `leftWheel()` / `rightWheel()`: Individual wheel control
- `bothwheel()`: Synchronized wheel control

## Path Navigation States

The robot tracks path progress using the `countblack` counter:
- countblack=1: Initial forward movement
- countblack=3: Turn execution (left turn)
- countblack=4: Obstacle detection mode with ultrasonic
- States 5+: Line following and path completion

## Hardware Requirements

- STM32F103RB microcontroller
- HC-SR04 ultrasonic sensor (Trigger: PB15, Echo: PA10)
- 8-channel IR sensor array
- DC motors with motor driver
- Robot car chassis

## Dependencies

- STM32F10x Standard Peripheral Library
- SPI1 for sensor reading
- TIM1 for motor PWM and ultrasonic capture
- TIM2/TIM4 for wheel encoder

## How to Run

1. **Build**: Open project in Keil MDK and build
2. **Flash**: Program hex file to STM32
3. **Setup**: Place robot on track with black line
4. **Operate**: Robot follows path and detects obstacles

## Key Observations from Code Analysis

- Uses SPI with LSB first for floor sensors
- Ultrasonic distance threshold: 35cm for obstacle detection
- PWM period: 10000 counts (500Hz)
- Counters track intersection detection
- State machine handles turn decisions based on sensor patterns

## Sensor Mapping

```
Bit 0: Leftmost sensor
Bit 7: Rightmost sensor
reading&(1<<3) - Center-left
reading&(1<<4) - Center
reading&(1<<5) - Center-right
```

## Differences from Demo4B

Demo4A uses **counter-based state progression** with obstacle detection:
- **countblack** counter tracks path progress
- Checks for intersections (all sensors detecting line)
- Obstacle detection at countblack=4
- Different turn timing and PWM values

Demo4B uses **immediate obstacle check at start** with different path logic:
- Checks distance immediately after starting (countblack=1)
- Different turn sequences and timing
- More responsive to immediate obstacles