## Project Overview

Design and development of a fully 3D-printed, remote-controlled robotic dog. The project focuses on building an advanced embedded system capable of coordinating the movement of 4 legs, integrating proximity sensors, and managing Bluetooth Low Energy (BLE) communication via an autonomous LiPo power supply. The physical prototype was based on the Spotmicro open-source design and modified using TinkerCad to accommodate the specific electronic components.

<img width="1536" height="1024" alt="cat_and_robot" src="https://github.com/user-attachments/assets/06586ff3-75fc-4dd4-bfbd-12653e28da37" />

---

## Hardware Architecture

The robot's hardware ecosystem is built around high-performance and lightweight components:

* **Microcontroller:** Arduino Portenta H7, chosen for its ample RAM (8-16 MB), integrated flash, and ability to handle complex code and communication buffers.
* **Actuators:** 12x MG996R Servomotors, each driven by a separate PWM signal from the microcontroller.
* **Sensors:** HC-SR04 Ultrasonic Sensor for obstacle detection.
* **Power Supply:** 2x 2S LiPo Batteries (7.4V, 6200mAh) with a voltage regulation system to protect the board and logic circuits.

---

## Firmware & Dual-Core Processing

To ensure real-time responsiveness and stable Bluetooth connectivity, the firmware leverages the Portenta H7's dual-core architecture:

* **Cortex-M4 (Real-Time Core):** Dedicated to handling the HC-SR04 proximity sensor. It triggers the 40kHz acoustic burst, measures the echo duration, and calculates the physical distance.
* **Cortex-M7 (Application Core):** Executes the main logic, including BLE communication and the complex servo motor kinematics.
* **Inter-Core Communication:** The two cores exchange data asynchronously using the **RPC (Remote Procedure Call)** protocol. The M4 core calculates the distance and sends it via an internal shared queue to the M7 core.

---

## Connectivity & Control Protocol

The robot is controlled remotely via a smartphone using the `MicroBlue` app over a Bluetooth Low Energy (BLE) connection.

* **Custom Communication Protocol:** To ensure reliable command execution within the 20-byte BLE limit, a custom state-machine protocol was developed using ASCII control characters:
  * `SOH` (Start of Header): Indicates the beginning of the command ID.
  * `STX` (Start of Text): Indicates the beginning of the associated value.
  * `ETX` (End of Text): Marks the end of the payload, triggering execution.
* **Software Debouncing:** Implemented to prevent command flooding and ensure smooth movements.

---

## Features & Kinematics

The system currently supports various pre-programmed states and behaviors:

* **Basic Stances:** Stand up and Sit down commands mapped to the D-Pad.
* **"Try Catch Me" Mode:** An autonomous behavioral mode where the robotic dog detects objects in front of it (via the HC-SR04) and automatically moves backward to avoid them.
* **Granular Control:** Text commands can be sent to manipulate individual servos (e.g., `"ARF 70"` sets the front-right leg to 70 degrees).

---

## Future Implementations

* **I2C PWM Driver:** Integration of the PCA9685 module for optimized and centralized servomotor management.
* **Computer Vision:** Adding the Portenta H7 Vision Shield camera module for visual recognition.
* **Dynamic Balancing:** Implementation of a gyroscope to achieve a smoother, self-balancing walking gait.

The 3D model used for this project can be found at this link:
https://www.thingiverse.com/thing:3445283
