# Demo 4B: Advanced Line Tracking with Early Obstacle Detection

## Overview

This demo implements an advanced line-tracking robot car similar to Demo4A, but with different path logic and earlier obstacle detection. The robot checks for obstacles immediately after starting, providing quicker response to blocking objects.

## What the Code Does

- Reads 8-channel IR sensor array via SPI for line detection
- Uses state machine with immediate obstacle check at startup
- Integrates HC-SR04 ultrasonic sensor for distance measurement
- Controls motors via TIM1 PWM with differential drive
- LED output for debugging sensor values

## Key Code Functions

- `readFloor()`: Initiates SPI communication to read floor sensors
- `LED8(unsigned char ch)`: Displays sensor values on 8-LED output
- `TIM1_CC_IRQHandler()`: Handles ultrasonic echo for distance calculation
- `startGettingDistance()`: Triggers ultrasonic sensor pulse
- `leftWheel()` / `rightWheel()`: Individual wheel control

## Path Navigation States

The robot tracks path progress differently from Demo4A:
- countblack=1: Immediate ultrasonic distance check at start
- countblack=2: Turn execution
- countblack=3+: Line following with intersection detection
- countblack>6: Path completion (stops)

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
4. **Operate**: Robot follows path with early obstacle detection

## Key Observations from Code Analysis

- Initial countblack=1 (vs Demo4A starts at 0)
- Immediate distance check with 5 second delay at start
- Different turn sequence timing (350ms vs 500ms)
- Different sensor pattern for intersection detection
- Stops permanently after countblack>6

## Differences from Demo4A

| Feature | Demo4A | Demo4B |
|---------|--------|--------|
| Initial countblack | 0 | 1 |
| Obstacle check | At countblack=4 | At countblack=1 |
| Turn timing | 500ms | 350ms |
| Path completion | Continuous loop | Stops after state 6 |
| Intersection detection | All sensors active | Different pattern |

## Sensor Mapping

```
Bit 0: Leftmost sensor
Bit 7: Rightmost sensor
reading&(1<<0) - Leftmost
reading&(1<<3) - Center-left
reading&(1<<4) - Center
reading&(1<<7) - Rightmost
```

## Comparison with Other Demos

- **Demo1 (Remote/Joystick/Ultrasound)**: Manual or simple autonomous control
- **Demo2**: Basic line following without obstacle detection
- **Demo3**: Complex state machine with PID (disabled) and path tracking
- **Demo4A**: Counter-based path with mid-path obstacle detection
- **Demo4B**: Immediate obstacle check at start with simpler path completion