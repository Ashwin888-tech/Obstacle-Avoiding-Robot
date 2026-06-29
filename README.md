# Obstacle Avoiding Robot

## Overview

The Obstacle Avoiding Robot is an Arduino-based autonomous mobile robot capable of navigating through an environment while avoiding obstacles and preventing boundary crossing.

The robot uses an ultrasonic sensor mounted on a servo motor to scan its surroundings and determine the safest direction to move. Additionally, two IR sensors detect boundary lines to prevent the robot from moving outside the designated area.

This project demonstrates the integration of sensors, actuators, and autonomous decision-making in embedded robotic systems.

---

## Features

* Autonomous obstacle detection
* Servo-based ultrasonic scanning
* Automatic left/right path selection
* Boundary detection using dual IR sensors
* Autonomous forward, reverse, left and right movement
* Real-time obstacle avoidance
* Arduino-based embedded control

---

## Hardware Components

* Arduino Uno
* Adafruit Motor Shield (L293D)
* HC-SR04 Ultrasonic Sensor
* SG90 Servo Motor
* 2 × IR Sensors
* DC Motors
* Robot Chassis
* Battery Pack

---

## Software Used

* Arduino IDE
* Embedded C++
* AFMotor Library
* Servo Library

---

## Working Principle

1. The robot continuously moves forward.
2. The ultrasonic sensor measures the distance ahead.
3. If an obstacle is detected within the predefined threshold:

   * The robot stops.
   * The servo rotates the ultrasonic sensor to scan the left and right directions.
   * The available distances are compared.
   * The robot turns toward the direction with greater clearance.
4. The IR sensors continuously monitor the ground.
5. If either IR sensor detects the boundary, the robot reverses and changes direction.

---

## Project Structure

```text
Obstacle-Avoiding-Robot/
│
├── Obstacle_Avoidance_Robot.ino
├── README.md
└── LICENSE
```

---

## Applications

* Autonomous mobile robots
* Educational robotics
* Robotics competitions
* Embedded systems learning
* Obstacle navigation research

---

## Future Improvements

* Bluetooth or Wi-Fi control
* LiDAR-based navigation
* Camera-based obstacle detection
* SLAM integration
* GPS navigation
* Machine Learning-based path planning

---

## Author

**Ashwin Bhat**

Electronics and Communication Engineering Student

---

## License

This project is licensed under the MIT License.
