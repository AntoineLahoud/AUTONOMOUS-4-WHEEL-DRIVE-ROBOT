Autonomous Obstacle Avoidance Robot (PIC18F45K22)

This project implements an autonomous mobile robot using the PIC18F45K22 microcontroller. The robot is capable of navigating its environment and avoiding obstacles using an ultrasonic sensor and a servo-mounted scanning mechanism. It continuously measures the distance ahead and makes real-time decisions to move forward, stop, or change direction based on detected obstacles.

The system uses an HC-SR04 ultrasonic sensor to measure distances and determine whether an object is within a critical range. When an obstacle is detected, the robot stops and rotates the servo motor to scan both left and right directions. It then compares the measured distances and chooses the direction with more free space before proceeding. This allows the robot to intelligently navigate around obstacles without human intervention.

Motor control is handled through digital output pins connected to a motor driver, enabling forward, backward, left, and right movements. A timer-based interrupt mechanism is used to generate precise PWM signals for controlling the servo motor position. Additionally, timers are utilized to measure the echo pulse duration from the ultrasonic sensor, which is converted into distance in centimeters.

The project demonstrates key embedded systems concepts, including real-time control, interrupt handling, sensor integration, and low-level hardware programming in C. It is developed using MPLAB and the C18 compiler, and highlights how microcontrollers can be used to build intelligent autonomous systems.
