// 1-DOF Solar Tracker: Elegoo Nano + SparkFun TB6612FNG + Dual LDRs
// Slope-based occlusion hold + CSV telemetry logging
//Author: Leo Li
//Dec 2, 2026

const int LDR_LEFT  = A1;  // Left LDR voltage divider midpoint
const int LDR_RIGHT = A2;  // Right LDR voltage divider midpoint

// TB6612FNG Channel A pins
const int AIN1 = 4;  // Direction pin 1
const int AIN2 = 5;  // Direction pin 2
const int PWMA = 6;  // PWM speed pin

// Motor and Closed-Loop Tracking Parameters
float Kc = 0.8;    // Proportional gain (kept for reference)
int minPwm = 70;   // Minimum PWM to overcome gearbox friction/stiction
int maxPwm = 220;  // Maximum PWM cap for smooth tracking

int deadband = 90;  // ADC difference threshold to hold position without jitter
int slowPwm  = 55;  // Fixed slow PWM duty cycle used for motor drive

// Slope-based occlusion hold parameters (20 ms sample period)
const int steepDropThreshold = 45;      // Steep negative drop in (L + R) per loop to enter hold
const int flatSlopeThreshold = 12;      // Max |slope| per loop considered "less steep" / settled
const int calmSamplesNeeded  = 5;       // Consecutive calm samples (~100 ms) to release hold
const unsigned long maxHoldMs = 3000;   // Safety cap (ms) so hold never gets stuck

bool occlusionHold = false;
int calmCount = 0;
int prevSumLight = -1;
unsigned long holdStartMs = 0;
int pwmApplied = 0;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  stopMotor();
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();

  //Compute differential tracking error and total ambient illumination
  int leftVal  = analogRead(LDR_LEFT) + 200;
  int rightVal = analogRead(LDR_RIGHT);
  int err      = leftVal - rightVal;
  int sumLight = leftVal + rightVal;

  // Enter hold if total light drops sharply (e.g., hand wave, bird, or branch shadow)
  int slope = 0;
  if (prevSumLight >= 0) {
    slope = sumLight - prevSumLight; // Rate of change in total light (ADC counts / 20 ms)

    if (!occlusionHold) {
      if (slope <= -steepDropThreshold) {
        occlusionHold = true;
        calmCount = 0;
        holdStartMs = now;
      }
    } else {
      // Remain in hold until light intensity stabilizes (slope flattens) or safety timeout hits
      bool timedOut = (now - holdStartMs) >= maxHoldMs;
      if (abs(slope) <= flatSlopeThreshold) {
        calmCount++;
        if (calmCount >= calmSamplesNeeded || timedOut) {
          occlusionHold = false;
          calmCount = 0;
        }
      } else {
        // Light is still changing rapidly (e.g., shadow exiting); reset calm counter
        calmCount = 0;
        if (timedOut) {
          occlusionHold = false;
        }
      }
    }
  }
  prevSumLight = sumLight;

  // Closed-loop motor actuation: freeze during occlusion or inside +/-90 deadband
  if (occlusionHold || abs(err) <= deadband) {
    stopMotor();
  } else {
    if (err > 0) {
      // Turn toward left LDR
      digitalWrite(AIN1, LOW);
      digitalWrite(AIN2, LOW);
      digitalWrite(AIN1, HIGH);
    } else {
      // Turn toward right LDR
      digitalWrite(AIN2, LOW);
      digitalWrite(AIN1, LOW);
      digitalWrite(AIN2, HIGH);
    }

    pwmApplied = slowPwm;
    analogWrite(PWMA, pwmApplied);
  }

  // CSV format: time_ms,L,R,err,sumLight,slope,hold,pwm
  Serial.print(now);
  Serial.print(",");
  Serial.print(leftVal);
  Serial.print(",");
  Serial.print(rightVal);
  Serial.print(",");
  Serial.print(err);
  Serial.print(",");
  Serial.print(sumLight);
  Serial.print(",");
  Serial.print(slope);
  Serial.print(",");
  Serial.print(occlusionHold ? 1 : 0);
  Serial.print(",");
  Serial.println(pwmApplied);

  // Maintain ~50 Hz (20 ms) discrete-time sampling period
  delay(20);
}

void stopMotor() {
  // Coast/stop on TB6612FNG
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 0);
  pwmApplied = 0;
}
