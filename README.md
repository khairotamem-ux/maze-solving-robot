# Maze-Solving Robot 🤖

An autonomous robot built with Arduino that navigates through mazes in real time using a single ultrasonic sensor mounted on a servo motor, with no pre-mapped path required.

## How It Works

The robot continuously measures the distance to obstacles in front of it. When the path ahead is clear, it drives forward. When it detects a wall or obstacle, it:

1. Stops and reverses slightly to create scanning room.
2. Sweeps the ultrasonic sensor (via the servo motor) to the right and reads the distance.
3. Sweeps the sensor to the left and reads the distance.
4. Compares the two readings and turns toward the more open direction.
5. If both sides are blocked, it reverses further and turns around.

This reactive, sensor-driven approach lets the robot solve unknown maze layouts on the fly, without needing the maze to be mapped in advance.

## Hardware

- Arduino-compatible microcontroller
- 1x Ultrasonic distance sensor (HC-SR04 or similar)
- 1x Servo motor (sensor sweep mechanism)
- 2x DC motors with motor driver (H-bridge)

## Pin Configuration

| Component        | Pin(s)     |
|-------------------|------------|
| Ultrasonic Trig   | 2          |
| Ultrasonic Echo   | 3          |
| Servo Motor       | 4          |
| Motor A (ENA/IN1/IN2) | 5 / 8 / 9  |
| Motor B (ENB/IN3/IN4) | 6 / 10 / 11 |

## Technologies Used

- C++ (Arduino)
- Ultrasonic sensing
- Servo-based directional scanning
- DC motor control via H-bridge driver

## File

- `maze_solving_robot.ino` — main robot control sketch

## Author

Mohammad Khair Ahmed Tamem
