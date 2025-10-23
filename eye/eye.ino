/**************************************************************************
 * ✅ Final Sync Patch Code ✅
 *
 * This code attempts to fix the synchronization issue by sending the
 * update command to the known-slow screen (right eye) first.
 * The fast screen (left eye) is forced to wait.
 **************************************************************************/

#include <Arduino.h>
#include <U8g2lib.h>

// --- The four simple states for the eyes ---
enum EyeState {
  STATE_OPEN,
  STATE_CLOSED, // This is the "blink"
  STATE_LOOK_LEFT,
  STATE_LOOK_RIGHT
};

// --- Global State ---
EyeState currentEyeState = STATE_OPEN;

// --- Display Objects on two separate software ports ---
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2_left(U8G2_R0, /* clock=*/ 3, /* data=*/ 2, /* reset=*/ U8X8_PIN_NONE);
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2_right(U8G2_R0, /* clock=*/ 5, /* data=*/ 4, /* reset=*/ U8X8_PIN_NONE);

// --- Animation Timers ---
#define ACTION_INTERVAL 3000 // Change action every 3 seconds
unsigned long nextActionTime = 0;

void setup() {
  u8g2_left.begin();
  u8g2_right.begin();

  // Set a stable communication speed
  u8g2_left.setBusClock(100000);
  u8g2_right.setBusClock(100000);

  nextActionTime = millis() + ACTION_INTERVAL;
}

void loop() {
  unsigned long currentTime = millis();

  // Every 3 seconds, switch to the next state in the sequence
  if (currentTime >= nextActionTime) {
    currentEyeState = (EyeState)((currentEyeState + 1) % 4); // Cycle through the 4 states
    nextActionTime = currentTime + ACTION_INTERVAL;
  }

  // --- Drawing Commands (New Synchronized Order) ---
  
  // 1. First, prepare both images in the Arduino's memory.
  u8g2_left.clearBuffer();
  u8g2_right.clearBuffer();
  drawEye(u8g2_left);
  drawEye(u8g2_right);

  // 2. Then, send the data to the screens.
  // ** THE FIX: We send to the slow (right) screen FIRST. **
  u8g2_right.sendBuffer();
  // ** The fast (left) screen is sent second, so it has to wait. **
  u8g2_left.sendBuffer();
}


// This function draws one eye based on the current state
void drawEye(U8G2 &u8g2) {
  int centerX = u8g2.getDisplayWidth() / 2;
  int centerY = u8g2.getDisplayHeight() / 2;
  int pupilOffsetX = 0; // Default to center

  // Set the pupil offset based on the state
  if (currentEyeState == STATE_LOOK_LEFT) {
    pupilOffsetX = -12;
  } else if (currentEyeState == STATE_LOOK_RIGHT) {
    pupilOffsetX = 12;
  }

  // Handle drawing for each state
  switch (currentEyeState) {
    case STATE_OPEN:
    case STATE_LOOK_LEFT:
    case STATE_LOOK_RIGHT:
      // Draw the standard open eye
      u8g2.setDrawColor(1);
      u8g2.drawFilledEllipse(centerX, centerY, 28, 26); // Eye shape
      u8g2.setDrawColor(0);
      u8g2.drawDisc(centerX + pupilOffsetX, centerY, 10); // Pupil with offset
      u8g2.setDrawColor(1);
      u8g2.drawDisc(centerX + pupilOffsetX + 5, centerY - 5, 4); // Sparkle
      break;

    case STATE_CLOSED:
      // Draw a simple, curved closed eye
      u8g2.setDrawColor(1);
      u8g2.drawRFrame(centerX - 25, centerY - 8, 50, 16, 8);
      break;
  }
}