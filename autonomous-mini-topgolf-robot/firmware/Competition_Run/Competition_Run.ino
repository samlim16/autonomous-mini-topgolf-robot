#include <Servo.h>

// Pin assignments
const int AIN1 = 22;
const int AIN2 = 23;
const int BIN1 = 24;
const int BIN2 = 25;
const int STBY = 26;
const int BUTTON_PIN = 30;
const int SERVO_A_PIN = 32;
const int SERVO_B_PIN = 34;
const int SERVO_C_PIN = 33;

Servo servoA;
Servo servoB;
Servo servoC;

// Movement timings (ms)
const unsigned long FORWARD_1 = 2521;
const unsigned long FORWARD_2 = 2521;
const unsigned long FORWARD_3 = 2039;
const unsigned long RIGHT_TURN = 1400;
const unsigned long REVERSE_1 = 294;
const unsigned long FORWARD_4 = 2066;

// Servo angles (degrees)
const int A_HOLD = 180;
const int B_HOLD = 75;
const int C_HOLD = 165;
const int A_RELEASE = 0;
const int B_RELEASE = 0;
const int C_RELEASE = 0;

const unsigned long MOTOR_SETTLE = 750;
const unsigned long RELEASE_DELAY = 1000;
const unsigned long SERVO_SETTLE = 500;
const unsigned long START_DELAY = 500;
bool courseStarted = false;

void stopMotors() {
  digitalWrite(STBY, LOW);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
}

void setSide(int pin1, int pin2, int direction) {
  if (direction > 0) {
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, LOW);
  } else if (direction < 0) {
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, HIGH);
  } else {
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, LOW);
  }
}

void moveTimed(int left, int right, unsigned long duration) {
  digitalWrite(STBY, LOW);
  setSide(AIN1, AIN2, left);
  setSide(BIN1, BIN2, right);
  digitalWrite(STBY, HIGH);
  delay(duration);
  stopMotors();
  delay(MOTOR_SETTLE);
}

void forward(unsigned long duration) { moveTimed(1, 1, duration); }
void backward(unsigned long duration) { moveTimed(-1, -1, duration); }
void turnRight(unsigned long duration) { moveTimed(1, -1, duration); }

void releaseBall(Servo &servo, int angle) {
  stopMotors();
  servo.write(angle);
  delay(RELEASE_DELAY);
  delay(SERVO_SETTLE);
}

void runCourse() {
  delay(START_DELAY);
  forward(FORWARD_1); // Approach purple target
  forward(FORWARD_2); // Finish approach
  releaseBall(servoB, B_RELEASE);
  forward(FORWARD_3); // Travel toward red row
  turnRight(RIGHT_TURN);
  backward(REVERSE_1);
  releaseBall(servoC, C_RELEASE);
  forward(FORWARD_4);
  releaseBall(servoA, A_RELEASE);
  stopMotors();
}

void setup() {
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, LOW);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  stopMotors();
  servoA.attach(SERVO_A_PIN);
  servoB.attach(SERVO_B_PIN);
  servoC.attach(SERVO_C_PIN);
  servoA.write(A_HOLD);
  servoB.write(B_HOLD);
  servoC.write(C_HOLD);
  delay(1000);
  while (digitalRead(BUTTON_PIN) == LOW) { delay(10); }
}

void loop() {
  if (!courseStarted && digitalRead(BUTTON_PIN) == LOW) {
    delay(40);
    if (digitalRead(BUTTON_PIN) == LOW) {
      courseStarted = true;
      runCourse();
      stopMotors();
    }
  }
}
