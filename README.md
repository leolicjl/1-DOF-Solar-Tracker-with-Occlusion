# 1-DOF-Solar-Tracker-with-Occlusion
1-DOF closed-loop solar tracker built with an Elegoo Nano, SparkFun TB6612FNG, GA12-N20 gearmotor, dual GL5528 LDRs, and a trimmed popsicle-stick frame, featuring slope-based transient occlusion hold, MATLAB/Simulink modeling, and CSV serial telemetry.

## Overview
This project implements a **1-DOF closed-loop solar tracker** designed for a Signals & Systems course project. Starting from a continuous-time electromechanical model and MATLAB/Simulink simulations, the system was built into a physical bench and panel prototype using an **Elegoo Nano**, **SparkFun TB6612FNG** motor driver, **6V 70 RPM GA12-N20** DC gearmotor, **10 g 60×60 mm solar panel**, and **dual GL5528 LDR voltage dividers** (with 10 kΩ pull-down resistors) mounted on a **trimmed popsicle-stick frame** with a center light-blocking baffle.

### Key Features
* **Closed-Loop Angle Tracking:** Reads left/right LDR signals (`A1`, `A2`), applies sensor calibration (`+200` Left-LDR offset) and a `±90` deadband to prevent jitter, and drives bidirectional PWM speed control on hardware PWM pin `D6` (`AIN1`/`AIN2` on `D4`/`D5`).
* **Slope-Based Transient Occlusion Hold:** Monitors the combined light sum (`L + R`) and its sample-to-sample slope (`20 ms` loop) to freeze motor motion during brief passing shadows (such as birds or moving branches) and resume tracking once the slope flattens.
* **MATLAB / Simulink & CSV Telemetry:** Pairs continuous-time transfer function and Simulink models with real-time CSV serial logging (`t_ms,L,R,err,sumLight,slope,hold,pwm`) to compare simulated and experimental responses.

## How to Run the Project

### 1. Hardware & Wiring Setup
* Connect the dual GL5528 LDR voltage dividers (with 10 kΩ pull-down resistors) to `A1` (left LDR) and `A2` (right LDR) on the Elegoo Nano, sharing a common ground.
* Wire the SparkFun TB6612FNG motor driver channel A to `AIN1 = D4`, `AIN2 = D5`, and hardware PWM pin `PWMA = D6`, with the 6V GA12-N20 gearmotor connected to the motor output terminals.
* Mount the 60×60 mm solar panel, left/right LDRs, and center opaque baffle so the sensors rotate with the panel and leave slack in the leads.

### 2. Flash Firmware & Log Telemetry
1. Open the Elegoo Nano sketch in the Arduino IDE, select your board/port, and upload the code.
2. Open the **Serial Monitor** set to `9600` baud to view live CSV rows formatted as `t_ms,L,R,err,sumLight,hold,pwm`.
3. Shine a light source and move it left/right to verify tracking toward balance, then wave a hand or card across the light path to test occlusion hold and slope-based recovery.
4. Select and copy the CSV rows from the Serial Monitor into a plain text file saved as `tracker_data.csv` in your MATLAB folder.

### 3. Run Simulations & Plot Results in MATLAB
1. Open MATLAB and set the current folder to your project's MATLAB/Simulink directory.
2. Run your continuous-time transfer function / Simulink model to generate simulated step and gain-sweep responses.
3. Run your plotting script with `tracker_data.csv` to inspect tracking error against the `±90` deadband, combined light `L + R`, and `hold` state over time.
