# RobotCar — Autonomous Line-Following & Light-Signal Robot (Arduino)

An autonomous line-following robot car powered by **Arduino Uno R3**, combining a **5-channel IR sensor array**, **ultrasonic obstacle detection**, and **LDR blink-signal recognition** to navigate black-line tracks, handle dashed-line gaps, make sharp turns, and choose directions at intersections.

## Hardware, Track & Circuit Diagram

### Assembled Prototype
![Assembled Robot Car](docs/robot-car.jpg)

### Competition Track
![Competition Track](docs/track.jpg)

### Circuit Diagram
![Circuit Diagram](docs/circuit-diagram.png)
*Note: The schematic labels the motor driver as `L289N` (typo for `L298N`) and shows `220 Ω` resistors on the IR LEDs, whereas the report parts list specifies `1 kΩ` resistors (`5×`). In `car-2.ino`, `sensor1`–`sensor5` are mapped in reverse order (`A4`–`A0`).*

## Key Features & Algorithms
- **5-Sensor Line Following:** Reads 5× TCRT5000 reflective IR sensors (`A4`–`A0`) against a threshold (`detect = 700`) to select steering routines (`Forward()`, `quiteLeft()`/`quiteRight()`, `turnLeft()`/`turnRight()`, and sharp corner turns `hturnLeft()`/`hturnRight()`).
- **Dashed-Line Recovery:** When all 5 IR sensors detect white, the car starts a `millis()` timer while continuing straight. If no black line is detected after `1250 ms`, it reverses (`Back()`) until any IR sensor reacquires the line.
- **Intersection Light-Signal Control:** Upon detecting a full black line at an intersection (`split = 1`), the robot stops and monitors the LDR sensor (`A5`) for blink signals (readings between `50` and `550`):
  - **1 blink:** Turns left and toggles sharp-turn mode (`ptlight`).
  - **More than 1 blink:** Turns right and toggles sharp-turn mode (`ptlight`).
  - **No blink within `6000 ms`:** Defaults to a slight left maneuver (`sturnLeft()`).
- **Obstacle Avoidance:** Measures distance via ultrasonic sensor, halts when `distance < 10 cm`, and resumes forward motion once clearance exceeds `15 cm`.

## Hardware Components
- 1× Arduino Uno R3
- 1× L298N Dual Motor Controller Module
- 2× DC Motors & 2× Wheels
- 5× TCRT5000 Reflective IR Sensors (with 5× 1 kΩ and 5× 10 kΩ resistors)
- 1× LDR Light Sensor Module
- 1× Ultrasonic Distance Sensor (HC-SR04 / equivalent)
- Battery holder, 2× batteries, chassis plates, standoffs, perfboard, and jumper wires

## Pin Mapping (`car-2.ino`)

| Component | Function | Arduino Pin |
| :--- | :--- | :--- |
| L298N (Right Motor) | PWM Speed (`enR`) / Direction (`inR2`, `inR1`) | `5` / `3`, `4` |
| L298N (Left Motor) | PWM Speed (`enL`) / Direction (`inL2`, `inL1`) | `10` / `8`, `9` |
| TCRT5000 IR Array | Line Detection (`sensor1`–`sensor5`) | `A4`–`A0` |
| LDR Sensor | Blink-Signal Detection (`lightsensor`) | `A5` |
| Ultrasonic Sensor | `Trig` / `Echo` | `11` / `12` |

## Files
- `car-2.ino` — Final Arduino sketch (line following, dashed-line recovery, LDR signal handling, ultrasonic obstacle stop)
- `RobotCar_Report.pdf` — Course report with design overview, component breakdown, and code explanations
- `docs/` — Extracted images used in this README (`robot-car.jpg`, `track.jpg`, `circuit-diagram.png`)

## Getting Started
1. Assemble the chassis and wire the L298N driver, 5× TCRT5000 sensors, LDR sensor, and ultrasonic sensor according to the pin mapping above and the circuit diagram.
2. Open `car-2.ino` in **Arduino IDE**, select **Arduino Uno** as the board, choose the correct COM port, and upload.
3. Open **Serial Monitor** at `9600` baud if you want to calibrate `detect`, LDR thresholds, or ultrasonic distance readings for your track lighting.

## Known Limitations
- Lines 131 and 135 (`sligthLeft()` / `sligthRight()`) repeat the exact same sensor conditions as `Forward()` on lines 110 and 114, so those two branches are currently unreachable.
- When `distance < 10` sets `block = 1` and calls `stopCar()`, the same loop iteration still enters `if (split == 0)` before exiting `while (block == 0)` (can be prevented with `else if (split == 0)`).
- `pulseIn(echoPin, HIGH)` has no short timeout; if no echo returns and it times out to `0`, `distance < 10` can trigger a false stop.
- `Wtrig` and `lForward()` remain declared in `car-2.ino` without being called.

---
*Note: Developed as a collaborative team project (2 members) for 01076001 Introduction to Computer Engineering at King Mongkut's Institute of Technology Ladkrabang (KMITL), Semester 1 / 2024.*
