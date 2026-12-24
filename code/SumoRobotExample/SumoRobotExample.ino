/*
 * SumoRobotExample.ino
 *
 * EXAMPLE / RECONSTRUCTED SKETCH - not the original firmware.
 * No original code was supplied with the build photos; this sketch shows
 * how the photographed hardware (Arduino UNO + L298N + two GA25-370
 * geared motors) is driven with differential-drive control.
 * Replace it with the original sketch when available.
 *
 * Wiring (typical):
 *   UNO D8  -> L298N IN1     UNO D12 -> L298N IN3
 *   UNO D9  -> L298N IN2     UNO D13 -> L298N IN4
 *   UNO D10 -> L298N ENA     UNO D11 -> L298N ENB
 *   UNO GND -> L298N GND     Battery -> L298N motor supply
 *   L298N OUT1/OUT2 -> left motor, OUT3/OUT4 -> right motor
 */

// Left motor
const int IN1 = 8;
const int IN2 = 9;
const int ENA = 10;  // PWM

// Right motor
const int IN3 = 12;
const int IN4 = 13;
const int ENB = 11;  // PWM

// Drive one motor: speed -255 (full reverse) .. 0 (stop) .. 255 (full forward)
void driveMotor(int inA, int inB, int en, int speed) {
  speed = constrain(speed, -255, 255);
  if (speed > 0) {
    digitalWrite(inA, HIGH);
    digitalWrite(inB, LOW);
  } else if (speed < 0) {
    digitalWrite(inA, LOW);
    digitalWrite(inB, HIGH);
  } else {
    digitalWrite(inA, LOW);
    digitalWrite(inB, LOW);
  }
  analogWrite(en, abs(speed));
}

// Differential drive: independent left/right wheel speeds
void drive(int leftSpeed, int rightSpeed) {
  driveMotor(IN1, IN2, ENA, leftSpeed);
  driveMotor(IN3, IN4, ENB, rightSpeed);
}

void forward(int speed)  { drive(speed, speed); }
void reverse(int speed)  { drive(-speed, -speed); }
void spinLeft(int speed) { drive(-speed, speed); }   // turn on the spot
void spinRight(int speed){ drive(speed, -speed); }
void stopMotors()        { drive(0, 0); }

// Ramp both wheels up to target speed to avoid wheelspin at launch
void launch(int targetSpeed) {
  for (int s = 0; s <= targetSpeed; s += 5) {
    forward(s);
    delay(10);
  }
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  stopMotors();
}

void loop() {
  // Simple demonstration sequence - replace with sensor/remote logic.
  launch(255);        // charge / push
  delay(2000);
  stopMotors();
  delay(500);
  spinRight(180);     // turn on the spot to face a new direction
  delay(600);
  stopMotors();
  delay(500);
  reverse(180);       // back away
  delay(800);
  stopMotors();
  delay(2000);
}
