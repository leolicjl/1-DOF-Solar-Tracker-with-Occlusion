// 1-DOF Solar Tracker: Elegoo Nano + SparkFun TB6612FNG + Dual LDRs

const int LDR_LEFT = A1;   // Left LDR voltage divider midpoint
const int LDR_RIGHT = A2;  // Right LDR voltage divider midpoint

// TB6612FNG Channel A pins
const int AIN1 = 4;  // Direction pin 1
const int AIN2 = 5;  // Direction pin 2
const int PWMA = 6;  // PWM speed pin

float Kc = 0.8;    // Proportional gain (tune up/down during testing)
int minPwm = 70;   // Minimum PWM to overcome gearbox friction/stiction
int maxPwm = 220;  // Maximum PWM cap for smooth tracking

int deadband = 90;  // ADC difference threshold to hold position without jitter
int slowPwm = 55;

// Transient occlusion
const int dipThreshold = 45;                // Sudden drop in (L + R) over one loop to flag shadow
const int minTotalLight = 120;              //Minimum combined (L + R) for confident tracking
const unsigned long holdDurationMs = 1200;  // Hold position for 1.2 s during brief dip

int prevSumLight = -1;
unsigned long holdUntilMs = 0;

// Slope based hold
// const int steepDropThreshold = 45;  // Steep negative drop per 20 ms loop to enter hold
// const int flatSlopeThreshold = 12;  // Max |slope| per 20 ms loop considered "less steep"
// const int calmSamplesNeeded  = 5;   // Consecutive calm samples needed to resume tracking
// const unsigned long maxHoldMs = 3000; // Safety cap (ms) so hold never gets stuck

// bool occlusionHold = false;
// int calmCount = 0;
// int prevSumLight = -1;
// unsigned long holdStartMs = 0;
// int pwmApplied = 0;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  stopMotor();
  Serial.begin(9600);
}

void loop() {
  int leftVal = analogRead(LDR_LEFT) + 200;
  int rightVal = analogRead(LDR_RIGHT);
  int err = leftVal - rightVal;
  int sumLight = leftVal + rightVal;

  unsigned long now = millis();
  
  if (prevSumLight >= 0) {
    int deltaSum = sumLight - prevSumLight;

    if (deltaSum <= -dipThreshold || sumLight < minTotalLight) {
      holdUntilMs = now + holdDurationMs;
    }
  }

  bool isOccluded = (now < holdUntilMs);
  prevSumLight = sumLight;

  if (isOccluded || abs(err) <= deadband) {
    // Short brake / hold when light is balanced within deadband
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

    int pwmCmd = (int)(Kc * abs(err));
    int pwmOut = constrain(pwmCmd, minPwm, maxPwm);
    analogWrite(PWMA, slowPwm);
  }

  //for debug purposes
  // Serial.print("L: ");
  // Serial.print(leftVal);
  // Serial.print(" | R: ");
  // Serial.print(rightVal);
  // Serial.print(" | Err: ");
  // Serial.println(err);
  // Serial.print(sumLight);
  // Serial.print(" | Hold: ");
  // Serial.println(isOccluded ? "YES" : "NO");

  // CSV format: time_ms,L,R,err,sumLight,hold,pwm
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
  Serial.print(isOccluded ? 1 : 0);
  Serial.print(",");
  Serial.println(slowPwm);

  delay(20);
}

void stopMotor() {
  // Short brake on TB6612FNG (both inputs HIGH or both LOW; both LOW is coast/stop)
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  analogWrite(PWMA, 0);
}