# RobotCar — Autonomous Line-Following & Light-Signal Robot (Arduino)

An autonomous line-following robot car powered by **Arduino Uno R3**, combining a **5-channel IR sensor array**, **ultrasonic obstacle detection**, and **LDR blink-signal recognition** to navigate black-line tracks, handle dashed-line gaps, make sharp turns, and choose directions at intersections.

## Key Features & Algorithms
- **5-Sensor Line Following:** Reads 5× TCRT5000 reflective IR sensors (`A0`–`A4`) against a threshold (`detect = 700`) to select proportional steering routines (straight, slight turn, medium turn, full turn, and sharp corner turns).
- **Dashed-Line Recovery:** When all 5 IR sensors detect a white surface, the car starts a timer (`millis()`) while continuing straight. If no black line is detected after `1250 ms`, it reverses (`Back()`) until any IR sensor reacquires the line.
- **Intersection Light-Signal Control:** Upon detecting a full black line at an intersection, the robot stops and monitors the LDR sensor (`A5`) for blink signals (readings between `50` and `550`):
  - **1 blink:** Turns left and toggles sharp-turn mode (`ptlight`).
  - **More than 1 blink:** Turns right and toggles sharp-turn mode (`ptlight`).
  - **No blink within `6000 ms`:** Defaults to a slight left maneuver (`sturnLeft()`).
- **Obstacle Avoidance:** Measures distance with an ultrasonic sensor and halts if an obstacle is too close, resuming forward motion once clearance exceeds `15 cm`.

## Hardware Components
- 1× Arduino Uno R3
- 1× L298N Dual Motor Controller Module
- 2× DC Motors & 2× Wheels
- 5× TCRT5000 Reflective IR Sensors (with 5× 1 kΩ and 5× 10 kΩ resistors)
- 1× LDR Light Sensor
- 1× Ultrasonic Distance Sensor (HC-SR04 / equivalent)
- Battery holder, 2× batteries, chassis plates, standoffs, perfboard, and jumper wires

## Pin Mapping

| Component | Function | Arduino Pin |
| :--- | :--- | :--- |
| L298N (Right Motor) | PWM Speed (`enR`) / Direction (`inR2`, `inR1`) | `5` / `3`, `4` |
| L298N (Left Motor) | PWM Speed (`enL`) / Direction (`inL2`, `inL1`) | `10` / `8`, `9` |
| TCRT5000 IR Array | Line Detection (`s1`–`s5`) | `A0`–`A4` |
| LDR Sensor | Blink-Signal Detection | `A5` |
| Ultrasonic Sensor | `Trig` / `Echo` | `11` / `12` |

## Tech Stack
- **Embedded Software:** Arduino (C/C++)
- **Core Concepts:** Multi-sensor state control, non-blocking timing (`millis()`), PWM motor control
- **Documentation:** `RobotCar_Report.pdf`

## Getting Started
1. Assemble the chassis and wire the L298N driver, 5× TCRT5000 sensors, LDR sensor, and ultrasonic sensor according to the pin mapping above and the circuit diagram in `RobotCar_Report.pdf`.
2. Open the final `.ino` sketch (`car-2.ino` — verify against your build) in **Arduino IDE**.
3. Select **Arduino Uno** as the board, choose the correct COM port, and upload the sketch.
4. Optionally calibrate `detect` and LDR thresholds via **Serial Monitor** to match track surface and ambient lighting.

---
*Note: Developed as a collaborative team project (2 members) for 01076001 Introduction to Computer Engineering at King Mongkut's Institute of Technology Ladkrabang (KMITL), Semester 1 / 2024.*
