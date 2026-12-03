# Engineering Decisions & Observations Log

This log documents what happened during design, bench testing, and validation of the **1-DOF closed-loop solar tracker**, including why certain choices were changed along the way[cite: 5, 6].

## 1. Control Architecture & Modeling Evolution
* **From comparator states to microcontroller closed-loop control:** Early project notes sketched a comparator with discrete `west`, `stop`, and `east` motor states alongside continuous-time transfer function derivations and Simulink simulations[cite: 6]. Moving to an **Elegoo Nano** and **SparkFun TB6612FNG** allowed clean bidirectional control, deadband handling, real-time occlusion logic, and CSV serial logging.
* **Linearized model vs. real hardware:** The continuous-time transfer function and Simulink simulations captured ideal overdamped tracking behavior across gains ($K_c$ up to `100`), whereas physical hardware introduced deadband (`±90`), sensor offset, discrete `20 ms` sampling, gearbox stiction, and external shadow disturbances[cite: 5, 6].

## 2. Hardware & Sensor Fixes
* **Isolating LDR voltage dividers and calibrating mismatch:** Separate left and right GL5528 LDR voltage dividers (with 10 kΩ pull-downs on `A1` and `A2`) were isolated into distinct breadboard rows/columns to eliminate coupling, and a `- 20` offset (`rightVal = analogRead(LDR_RIGHT) - 20`) was added to compensate for sensor mismatch.
* **Moving PWM to a true hardware PWM pin:** Speed control was shifted to pin `D6` (`PWMA`) with direction pins on `D4` (`AIN1`) and `D5` (`AIN2`) so `analogWrite` produces proper hardware PWM drive on the Elegoo Nano.
* **Mounting LDRs with a center baffle on the rotating panel:** Mounting both LDRs on opposite sides of the 60×60 mm solar panel with a center opaque divider allowed the sensors to rotate with the panel and create a clear `L` vs. `R` light difference as the angle changed.

## 3. Motor Speed & Acoustic Observations
* **Fixed slow PWM (`slowPwm = 55`) over full proportional scaling:** Using a fixed low PWM value (`slowPwm = 55`) prevented the panel from whipping past the light source and kept motion controlled during bench and panel tests.
* **Distinguishing stall hum from normal PWM hum:** Very low PWM duty cycles that failed to overcome internal gearbox friction caused a hum without shaft rotation (stall), whereas a steady hum while the shaft turned smoothly came from the Nano's PWM switching frequency and was normal during free rotation.

## 4. Transient Occlusion Hold & Slope-Based Resumption
* **Why a hold was needed:** Waving a hand across the light path caused sharp dips in combined light (`L + R`) and spikes in `err`. Without an occlusion hold, brief passing shadows (like birds or branches) would trigger unwanted motor motion.
* **From fixed hold timer to slope-based release:** An initial `1.2 s` (`1200 ms`) fixed hold timer proved the concept—and re-triggered across closely spaced hand waves (~1.05–1.15 s apart)—but following instructor feedback, the firmware was updated to track the sample-to-sample **slope** of `sumLight` (`slope = sumLight - prevSumLight`), entering hold on a steep negative drop and resuming tracking once the slope flattens (`|slope| <= flatSlopeThreshold`) across consecutive calm samples[cite: 5].
