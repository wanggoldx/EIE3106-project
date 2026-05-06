# Demo 1: Ultrasound Distance Measurement

## Overview

This demo implements ultrasonic distance measurement using the HC-SR04 sensor. The robot sends trigger pulses and measures the echo return time to calculate distance to obstacles.

## What the Code Does

- Generates 5μs trigger pulses on PB15 to trigger HC-SR04 sensor
- Uses TIM1 Channel 3 input capture to measure echo pulse width
- Calculates distance: `distance = (captureValue/6) - 69` (in mm)
- Outputs distance readings via USART3 at 9600 baud
- Uses TIM3 for microsecond delay functions

## Key Functions

- `TIM1_CH3_CH3N_init()`: Initializes TIM1 CH3 for echo input capture
- `TIM3_delay_us(int us)`: Creates microsecond delays using TIM3
- `USART3_init()`: Initializes USART3 for distance output
- `TIM1_CC_IRQHandler()`: Handles echo pulse measurement and calculates distance

## Hardware Configuration

- **Trigger Output**: PB15 (GPIO push-pull output)
- **Echo Input**: PA10 (TIM1 CH3 input capture)
- **USART3**: PB10 (TX), PB11 (RX) - Distance output

## Distance Calculation

```
captureValue = timer counter value at echo
distance (mm) = (captureValue / 6) - 69
```

The formula accounts for:
- Timer clock (1μs per count with prescaler 72)
- Speed of sound round-trip
- Calibration offset (-69mm)

## Dependencies

- STM32F10x Standard Peripheral Library
- TIM1 for input capture (echo measurement)
- TIM3 for microsecond delays
- USART3 for serial output

## How to Run

1. **Build**: Open `Demo1_remote_roborCar.uvprojx` in Keil MDK and build
2. **Flash**: Program hex file to STM32
3. **Connect**: 
   - HC-SR04 VCC to 5V, GND to GND
   - Trig pin to PB15
   - Echo pin to PA10
4. **Observe**: Distance readings appear on USART3 (9600 baud)

## Source File

- `Demo1_robotCar.c` - Main application source code

## Output Format

The code outputs distance in the format:
```
XXX MM \r\n
```

Where XXX is the distance in millimeters.

## Differences from Other Demo1 Variants

- **Demo1 (Remote)**: Controls motors based on serial commands
- **Demo1 (Joystick)**: Reads analog joystick/buttons for control input

This demo focuses on **ultrasonic sensing only** - no motor control. It demonstrates the fundamental distance measurement that is integrated into Demo3 and Demo4 for obstacle avoidance.