# 1-DOF-Solar-Tracker-with-Occlusion
1-DOF closed-loop solar tracker built with an Elegoo Nano, SparkFun TB6612FNG, GA12-N20 gearmotor, dual GL5528 LDRs, and a trimmed popsicle-stick frame, featuring slope-based transient occlusion hold, MATLAB/Simulink modeling, and CSV serial telemetry.

## Overview
This project implements a **1-DOF closed-loop solar tracker** designed for a Signals & Systems course project. Starting from a continuous-time electromechanical model and MATLAB/Simulink simulations, the system was built into a physical bench and panel prototype using an **Elegoo Nano**, **SparkFun TB6612FNG** motor driver, **6V 70 RPM GA12-N20** DC gearmotor, **10 g 60×60 mm solar panel**, and **dual GL5528 LDR voltage dividers** (with 10 kΩ pull-down resistors) mounted on a **trimmed popsicle-stick frame** with a center light-blocking baffle.

### Key Features
* **Closed-Loop Angle Tracking:** Reads left/right LDR signals (`A1`, `A2`), applies sensor calibration (`-20` right-LDR offset) and a `±90` deadband to prevent jitter, and drives bidirectional PWM speed control on hardware PWM pin `D6` (`AIN1`/`AIN2` on `D4`/`D5`).
* **Slope-Based Transient Occlusion Hold:** Monitors the combined light sum (`L + R`) and its sample-to-sample slope (`20 ms` loop) to freeze motor motion during brief passing shadows (such as birds or moving branches) and resume tracking once the slope flattens.
* **MATLAB / Simulink & CSV Telemetry:** Pairs continuous-time transfer function and Simulink models with real-time CSV serial logging (`t_ms,L,R,err,sumLight,slope,hold,pwm`) to compare simulated and experimental responses.
