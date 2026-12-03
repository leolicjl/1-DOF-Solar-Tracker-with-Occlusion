# 1-DOF-Solar-Tracker-with-Occlusion
1-DOF closed-loop solar tracker built with an Elegoo Nano, SparkFun TB6612FNG, GA12-N20 gearmotor, dual GL5528 LDRs, and a trimmed popsicle-stick frame, featuring slope-based transient occlusion hold, MATLAB/Simulink modeling, and CSV serial telemetry[cite: 5, 6, 7].

## Overview
This project implements a **1-DOF closed-loop solar tracker** designed for my ELEX 7610 Linear Physical Systems course project[cite: 6, 7]. Starting from a continuous-time electromechanical model and MATLAB/Simulink simulations, the system was built into a physical bench and panel prototype using an **Elegoo Nano**, **SparkFun TB6612FNG** motor driver, **6V 70 RPM GA12-N20** DC gearmotor, **10 g 60×60 mm solar panel**, and **dual GL5528 LDR voltage dividers** (with 10 kΩ pull-down resistors) mounted on a **trimmed popsicle-stick frame** with a center light-blocking baffle[cite: 5, 6, 7].

### Key Features
- **Closed-Loop Angle Tracking:** Reads left/right LDR signals (`A1`, `A2`), applies sensor calibration (`+200` Left-LDR offset) and a `±90` deadband to prevent jitter, and drives bidirectional PWM speed control on hardware PWM pin `D6` (`AIN1`/`AIN2` on `D4`/`D5`)[cite: 5, 7].
- **Slope-Based Transient Occlusion Hold:** Monitors the combined light sum (`L + R`) and its sample-to-sample slope (`20 ms` loop) to freeze motor motion during brief passing shadows (such as birds or moving branches) and resume tracking once the slope flattens[cite: 5, 7].
- **MATLAB / Simulink & CSV Telemetry:** Pairs continuous-time transfer function and Simulink models with real-time CSV serial logging (`t_ms,L,R,err,sumLight,slope,hold,pwm`) to compare simulated and experimental responses[cite: 5, 6, 7].

---

## Repository Structure

| Path | Description |
| :--- | :--- |
| `solarpanel_arduino.ino` | Elegoo Nano firmware implementing differential LDR tracking, deadband hold, slope-based occlusion detection, and CSV serial telemetry |
| `solartracker.m` | MATLAB script for modeling, simulation, and plotting experimental tracker telemetry |
| `tracker_data.csv` | Logged serial telemetry dataset (`t_ms,L,R,err,sumLight,slope,hold,pwm`) captured during bench light-tracking and occlusion tests |
| `Engineering_Decisions_Log.md` | Personal notes, observations, and engineering decisions documenting how the project evolved |
| `notes/` | Handwritten derivations, block diagrams, parameter calculations, and planning notes (`Final project notes.pdf`) |
| `media/` | Demo video and exported MATLAB simulation and experimental response graphs[cite: 7] |

---

## Results & Media

### Simulated Closed-Loop Step Response
![Closed-Loop Step Response](media/closed_loop_step_response_graph.jpg)

### Experimental Tracking & Transient Occlusion Response
![Experimental Solar Tracker Response](media/solar_tracker_response_graph.jpg)

> **Demo Video:** Located in `media/` (`Solar Tracker Demo Video`—add a `.mp4` or `.mov` extension if needed for playback)[cite: 7].

---

## How to Run the Project

### 1. Hardware & Wiring Setup
- Connect the dual GL5528 LDR voltage dividers (with 10 kΩ pull-down resistors) to `A1` (left LDR) and `A2` (right LDR) on the Elegoo Nano, sharing a common ground.
- Wire the SparkFun TB6612FNG motor driver channel A to `AIN1 = D4`, `AIN2 = D5`, and hardware PWM pin `PWMA = D6`, with the 6V GA12-N20 gearmotor connected to the motor output terminals.
- Mount the 60×60 mm solar panel, left/right LDRs, and center opaque baffle so the sensors rotate with the panel and leave slack in the leads[cite: 5, 6, 7].

### 2. Flash Firmware & Log Telemetry
1. Open `solarpanel_arduino.ino` in the Arduino IDE, select your board and COM port, and upload the code[cite: 7].
2. Open the **Serial Monitor** set to `9600` baud to view live CSV rows formatted as `t_ms,L,R,err,sumLight,slope,hold,pwm`[cite: 7].
3. Shine a light source and move it left/right to verify tracking toward balance, then wave a hand or card across the light path to test occlusion hold and slope-based recovery[cite: 5, 7].
4. Select and copy the CSV rows from the Serial Monitor into a plain text file saved as `tracker_data.csv` in your MATLAB folder[cite: 7].

### 3. Run Simulations & Plot Results in MATLAB
1. Open MATLAB and set the current folder to your project directory[cite: 7].
2. Run `solartracker.m` (and your Simulink model if running separately) to generate simulated step/gain responses and plot `tracker_data.csv`[cite: 7].
3. Inspect tracking error against the `±90` deadband, combined light `L + R`, `slope`, and `hold` state over time[cite: 5, 7].

---

## Bill of Materials

| Component | Qty | Specification / Notes | Role in Tracker |
| :--- | :---: | :--- | :--- |
| **Microcontroller** | 1 | Elegoo Nano (ATmega328P, 5 V logic, USB serial) | Closed-loop control, slope occlusion hold, CSV telemetry |
| **Motor Driver** | 1 | SparkFun TB6612FNG dual H-bridge driver | Bidirectional drive and PWM speed control on Channel A |
| **Geared DC Motor** | 1 | GA12-N20 6V 70 RPM gearmotor (~86 Ω winding resistance) | 1-DOF azimuth rotation of panel and sensor mount |
| **Solar Panel** | 1 | ~10 g, 60 × 60 mm mini solar panel | Rotating payload driven by the gearmotor |
| **Photoresistors (LDRs)** | 2 | GL5528 light-dependent resistors | Left and right differential light sensing |
| **Pull-Down Resistors** | 2 | 10 kΩ fixed resistors | Voltage dividers feeding `A1` and `A2` |
| **Frame & Baffle** | 1 set | Trimmed popsicle sticks + opaque center divider | Lightweight rotating mount, base, and shadow/angle divider |
| **Breadboard & Jumpers** | 1 set | Solderless breadboard + jumper/stranded leads | Isolated divider wiring and slack-loop panel leads |
| **Power Supply** | 1 | 6 V DC motor supply (plus USB 5 V from PC/Nano) | Drives GA12-N20 motor via TB6612FNG[cite: 5, 6, 7] |

---

## Pinout & Wiring

| Elegoo Nano Pin | Connected To | Signal / Direction | Notes |
| :--- | :--- | :--- | :--- |
| `A1` | Left LDR voltage divider midpoint | Analog Input (`0–1023` ADC) | Isolated divider; calibrated with `+200` offset |
| `A2` | Right LDR voltage divider midpoint | Analog Input (`0–1023` ADC) | Between 5 V/top LDR leg and 10 kΩ pull-down to `GND` |
| `D4` | TB6612FNG `AIN1` | Digital Output | Channel A direction control |
| `D5` | TB6612FNG `AIN2` | Digital Output | Channel A direction control |
| `D6` | TB6612FNG `PWMA` | Hardware PWM Output | Controls motor speed (`slowPwm`) |
| `GND` | TB6612FNG `GND`, 6 V supply `GND`, LDR pull-downs | Common Ground | Required reference across logic, sensors, and motor driver |
| `USB / 5V` | Host PC / Nano 5 V rail | Power & Serial (`9600` baud) | Powers Nano/LDR dividers and streams CSV telemetry[cite: 5, 6, 7] |

---

## Engineering Journey & Notes
See [`Engineering_Decisions_Log.md`](Engineering_Decisions_Log.md) and [`notes/`](notes/) for early mathematical modeling, parameter estimates, hardware troubleshooting, and the switch from a fixed occlusion hold timer to slope-based tracking recovery[cite: 5, 6, 7].
