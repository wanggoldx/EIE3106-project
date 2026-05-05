# EIE3106 - Embedded Systems and Robotics

## Course Overview

This course covers embedded systems programming and robotics applications using microcontroller-based robot cars. Students learn to interface sensors, actuators, and control systems to build autonomous robots.

## Topics Covered

- Infrared (IR) remote control
- Line tracking sensors
- Ultrasound distance sensing
- Motor control and driver circuits
- Embedded C programming
- Microcontroller interfaces (STM32)

## Demos

### Demo 1: IR Remote Controlled Robot Car
Basic robot car controlled via infrared remote. Students learn to:
- Interface IR receiver with microcontroller
- Decode IR remote signals
- Control DC motors for movement (forward, backward, left, right)

### Demo 2: Line Tracking Robot
Robot follows lines on the ground using reflective sensors. Students learn to:
- Interface IR reflective sensors
- Implement line detection algorithms
- Control motors based on sensor feedback

### Demo 3: Ultrasound Obstacle Avoidance
Robot detects and avoids obstacles using ultrasonic sensors. Students learn to:
- Interface ultrasound distance sensor (HC-SR04)
- Measure distance to objects
- Implement obstacle avoidance logic

### Demo 4: Advanced Line Tracking
Enhanced line tracking with specific road path navigation. Students learn to:
- Implement complex path following
- Handle intersections and turns
- Fine-tune sensor thresholds

## Learning Objectives

By the end of this course, students will be able to:
1. Interface various sensors with microcontrollers
2. Write embedded C programs for robot control
3. Implement basic autonomous navigation algorithms
4. Debug and tune robotic systems

## Hardware Requirements

- STM32 or compatible microcontroller
- Robot car chassis with DC motors
- IR receiver and remote
- Line tracking sensors (IR reflective)
- Ultrasound sensor (HC-SR04)
- Motor driver IC

## Software Requirements

- STM32CubeIDE or Keil MDK
- ST-Link programmer

## Key Concepts

| Concept | Description |
|---------|-------------|
| IR Communication |_decode remote signals for control |
| Line Tracking | Follow visual paths using sensors |
| Obstacle Avoidance | Detect and respond to obstacles |
| Motor Control | PWM and direction control |