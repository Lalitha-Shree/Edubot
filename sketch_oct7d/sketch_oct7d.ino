/**************************************************************************
 * 🏆 The Grand Finale: EduBot Presentation Code 🏆
 *
 * This is the final version, combining all the best features.
 * - Professional Boot-Up Sequence
 * - Motivational Quote
 * - Random "Fact of the Day"
 * - 2-Session Pomodoro Demo with super-fast timers
 * - Animated icons, progress bar, and session counter
 * - A clean "Demo Complete" ending
 **************************************************************************/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- LCD Configuration ---
LiquidCrystal_I2C lcd(0x27, 16, 2); // Use 0x3F if 0x27 doesn't work

// --- Motivational Quotes & Fun Facts ---
const char* quotes[] = { "Success is yours.", "Keep pushing.", "You've got this!", "Make it happen." };
const char* facts[] = { "Honey never spoils.", "Octopuses have 3 hearts.", "A day on Venus is longer than a year on Venus.", "Bananas are berries." };
const int numItems = 4;

// --- Pomodoro State Machine ---
enum PomodoroState { STUDY, BREAK, TRANSITION, DEMO_COMPLETE };
PomodoroState currentState = STUDY;
int sessionCounter = 0;

// --- Timers (3 seconds for demo!) ---
const unsigned long STUDY_DURATION = 3000;
const unsigned long BREAK_DURATION = 3000;
const unsigned long TRANSITION_DURATION = 2000;
unsigned long timerStartTime = 0;

// --- Custom Characters for Animations ---
byte pbar[8] = { 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111, 0b11111 };
byte focus[8] = { 0b01110, 0b10001, 0b10101, 0b10001, 0b01110, 0b00000, 0b00000, 0b00000 };
byte heart[8] = { 0b00000, 0b01010, 0b11111, 0b11111, 0b01110, 0b00100, 0b00000, 0b00000 };
byte bell[8] = { 0b00100, 0b01110, 0b01110, 0b11111, 0b11111, 0b00000, 0b00100, 0b00000 };


void setup() {
  lcd.init();
  lcd.backlight();
  randomSeed(analogRead(0));

  // Load custom characters
  lcd.createChar(0, pbar);
  lcd.createChar(1, focus);
  lcd.createChar(2, heart);
  lcd.createChar(3, bell);
  
  // --- Impressive Startup Sequence ---
  lcd.setCursor(0, 0); lcd.print("EduBot OS v1.0"); lcd.setCursor(0, 1); lcd.print("Booting..."); delay(1000);
  lcd.clear(); lcd.setCursor(0, 0); lcd.print("System Check..."); lcd.setCursor(0, 1);
  for (int i = 0; i < 16; i++) { lcd.write(byte(0)); delay(50); }
  delay(500);

  // Motivational Quote
  lcd.clear(); lcd.setCursor(0, 0); lcd.print("Quote of the Day:"); lcd.setCursor(0, 1);
  lcd.print(quotes[random(0, numItems)]);
  delay(3000);

  // --- New Feature: Fact of the Day ---
  lcd.clear(); lcd.setCursor(0, 0); lcd.print("Fact of the Day:"); lcd.setCursor(0, 1);
  lcd.print(facts[random(0, numItems)]);
  delay(4000);

  // Start the first study session
  timerStartTime = millis();
  currentState = STUDY;
  sessionCounter = 1;
}

void loop() {
  // If the demo is complete, do nothing.
  if (currentState == DEMO_COMPLETE) {
    return;
  }
  
  updatePomodoroState();
  displayStatus();
}

// Checks the timer and switches between states
void updatePomodoroState() {
  unsigned long currentTime = millis();
  unsigned long elapsedTime = currentTime - timerStartTime;

  if (currentState == STUDY && elapsedTime >= STUDY_DURATION) {
    currentState = TRANSITION;
    timerStartTime = currentTime;
  } else if (currentState == BREAK && elapsedTime >= BREAK_DURATION) {
    // Check if we have completed 2 sessions
    if (sessionCounter >= 2) {
      currentState = DEMO_COMPLETE; // End the demo
    } else {
      currentState = TRANSITION;
      timerStartTime = currentTime;
    }
  } else if (currentState == TRANSITION && elapsedTime >= TRANSITION_DURATION) {
    if (digitalRead(STUDY_DURATION) > digitalRead(BREAK_DURATION)) {
      currentState = BREAK;
    } else {
      currentState = STUDY;
      sessionCounter++;
    }
    timerStartTime = currentTime;
  }
}

// This function updates the LCD with the current status and animations
void displayStatus() {
  lcd.setCursor(0, 0);
  switch (currentState) {
    case STUDY: {
      lcd.print("Study Mode "); lcd.write(byte(1));
      lcd.setCursor(15,0); lcd.print(sessionCounter);
      break;
    }
    case BREAK: {
      lcd.print("Break Time "); lcd.write(byte(2));
      break;
    }
    case TRANSITION: {
      lcd.clear();
      lcd.setCursor(2, 0); lcd.print("Time's Up!");
      lcd.setCursor(7, 1);
      if (millis() % 1000 < 500) { lcd.write(byte(3)); } else { lcd.print(" "); }
      return;
    }
    case DEMO_COMPLETE: {
      lcd.clear();
      lcd.setCursor(1, 0); lcd.print("Demo Complete!");
      lcd.setCursor(3, 1); lcd.print("Good job!");
      return;
    }
  }

  // --- Visual Progress Bar is Back! ---
  unsigned long totalDuration = (currentState == STUDY) ? STUDY_DURATION : BREAK_DURATION;
  int progress = map(millis() - timerStartTime, 0, totalDuration, 0, 16);
  lcd.setCursor(0, 1);
  for (int i = 0; i < 16; i++) {
    if (i < progress) { lcd.write(byte(0)); } else { lcd.print("."); }
  }
}