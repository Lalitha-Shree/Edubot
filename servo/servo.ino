#include <Servo.h>

Servo LServo;  // Left Arm
Servo RServo;  // Right Arm
Servo HServo;  // Head

// Safe angle limits
const int L_MIN = 60;
const int L_MAX = 120;
const int R_MIN = 60;
const int R_MAX = 120;
const int H_LEFT = 70;
const int H_RIGHT = 110;
const int H_CENTER = 90;

int LPos = 90;
int RPos = 90;
int HPos = 90;
const int STEP_DELAY = 10; // smooth movement

void setup() {
  LServo.attach(9);
  RServo.attach(10);
  HServo.attach(11);

  LServo.write(LPos);
  RServo.write(RPos);
  HServo.write(HPos);
  delay(1000);
}

// Smooth movement function
void moveSmooth(int &pos, int target, Servo &servo) {
  while (pos != target) {
    if (pos < target) pos++;
    else if (pos > target) pos--;

    servo.write(pos);
    delay(STEP_DELAY);
  }
}

void loop() {
  // Step 1: Arms opposite, head left
  moveSmooth(LPos, L_MAX, LServo);
  moveSmooth(RPos, R_MIN, RServo);
  moveSmooth(HPos, H_LEFT, HServo);
  delay(300);

  // Step 2: Arms opposite, head right
  moveSmooth(LPos, L_MIN, LServo);
  moveSmooth(RPos, R_MAX, RServo);
  moveSmooth(HPos, H_RIGHT, HServo);
  delay(300);

  // Step 3: Return all to neutral
  moveSmooth(LPos, 90, LServo);
  moveSmooth(RPos, 90, RServo);
  moveSmooth(HPos, H_CENTER, HServo);
  delay(500);
}
