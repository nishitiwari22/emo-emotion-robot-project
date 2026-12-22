/*
  EMO - Emotion-Aware Interactive Robot
  Board: Arduino Uno / Nano (ATmega328P)
  Display: 16x2 I2C LCD (common address 0x27; change to 0x3F if needed)
  Inputs: HC-SR04 ultrasonic sensor + 3 push buttons
  Outputs: SG90 servo + LCD + optional passive buzzer

  IMPORTANT:
  This is an educational emotion-simulation system.
  It does NOT read a person's real emotions. It reacts to distance and
  button-selected feedback, then displays a programmed expression.

  Libraries:
  - Servo (comes with Arduino IDE)
  - LiquidCrystal_I2C (install from Library Manager)
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo headServo;

// Pin map
const byte TRIG_PIN = 9;
const byte ECHO_PIN = 10;
const byte SERVO_PIN = 6;
const byte BUZZER_PIN = 5;       // Optional; leave disconnected if unavailable
const byte HAPPY_BUTTON = 2;
const byte SAD_BUTTON = 3;
const byte CALM_BUTTON = 4;

// Tune these values during testing
const int NEAR_DISTANCE_CM = 25;
const int MID_DISTANCE_CM = 70;
const unsigned long IDLE_SLEEP_MS = 20000;
const unsigned long MANUAL_EMOTION_MS = 5000;
const unsigned long SENSOR_INTERVAL_MS = 250;

enum Emotion {
  HAPPY, SAD, CALM, CURIOUS, EXCITED, SLEEPY
};

Emotion currentEmotion = SLEEPY;
unsigned long lastInteraction = 0;
unsigned long manualEmotionUntil = 0;
unsigned long lastSensorRead = 0;
unsigned long lastButtonTime = 0;
int lastDistance = -1;
int lastServoAngle = 90;

const int SERVO_CENTER = 90;
const int SERVO_HAPPY = 115;
const int SERVO_SAD = 65;
const int SERVO_CURIOUS = 125;
const int SERVO_CALM = 85;
const int SERVO_SLEEPY = 70;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(HAPPY_BUTTON, INPUT_PULLUP);
  pinMode(SAD_BUTTON, INPUT_PULLUP);
  pinMode(CALM_BUTTON, INPUT_PULLUP);

  headServo.attach(SERVO_PIN);
  headServo.write(SERVO_CENTER);

  lcd.init();
  lcd.backlight();
  showStartup();

  lastInteraction = millis();
  delay(1200);
  setEmotion(CURIOUS);
}

void loop() {
  readButtons();

  if (millis() - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = millis();
    lastDistance = readDistanceCm();
    updateEmotionFromEnvironment();
  }
}

void showStartup() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hello! I am EMO");
  lcd.setCursor(0, 1);
  lcd.print("Let's interact!");
  beep(880, 100);
}

int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1; // no echo / out of range
  return (int)(duration * 0.0343 / 2.0);
}

void readButtons() {
  // Simple debounce: accept one press every 250 ms.
  if (millis() - lastButtonTime < 250) return;

  if (digitalRead(HAPPY_BUTTON) == LOW) {
    lastButtonTime = millis();
    lastInteraction = millis();
    manualEmotionUntil = millis() + MANUAL_EMOTION_MS;
    setEmotion(HAPPY);
  } else if (digitalRead(SAD_BUTTON) == LOW) {
    lastButtonTime = millis();
    lastInteraction = millis();
    manualEmotionUntil = millis() + MANUAL_EMOTION_MS;
    setEmotion(SAD);
  } else if (digitalRead(CALM_BUTTON) == LOW) {
    lastButtonTime = millis();
    lastInteraction = millis();
    manualEmotionUntil = millis() + MANUAL_EMOTION_MS;
    setEmotion(CALM);
  }
}

void updateEmotionFromEnvironment() {
  // A button-selected emotion remains visible briefly.
  if (millis() < manualEmotionUntil) return;

  if (lastDistance > 0 && lastDistance <= NEAR_DISTANCE_CM) {
    lastInteraction = millis();
    setEmotion(EXCITED);
  } else if (lastDistance > NEAR_DISTANCE_CM &&
             lastDistance <= MID_DISTANCE_CM) {
    lastInteraction = millis();
    setEmotion(CURIOUS);
  } else if (millis() - lastInteraction >= IDLE_SLEEP_MS) {
    setEmotion(SLEEPY);
  } else {
    // Keep a calm expression while waiting for interaction.
    setEmotion(CALM);
  }
}

void setEmotion(Emotion nextEmotion) {
  if (currentEmotion == nextEmotion) return;
  currentEmotion = nextEmotion;

  lcd.clear();
  lcd.setCursor(0, 0);

  switch (currentEmotion) {
    case HAPPY:
      lcd.print("EMO: HAPPY  ^_^");
      lcd.setCursor(0, 1);
      lcd.print("You made my day!");
      moveHead(SERVO_HAPPY);
      beep(1047, 90);
      break;

    case SAD:
      lcd.print("EMO: SAD     T_T");
      lcd.setCursor(0, 1);
      lcd.print("Need a friend?");
      moveHead(SERVO_SAD);
      beep(440, 180);
      break;

    case CALM:
      lcd.print("EMO: CALM    -_-");
      lcd.setCursor(0, 1);
      lcd.print("I am relaxed.");
      moveHead(SERVO_CALM);
      break;

    case CURIOUS:
      lcd.print("EMO: CURIOUS o_o");
      lcd.setCursor(0, 1);
      lcd.print("What is that?");
      moveHead(SERVO_CURIOUS);
      beep(784, 70);
      break;

    case EXCITED:
      lcd.print("EMO: EXCITED :D");
      lcd.setCursor(0, 1);
      lcd.print("Hello, friend!");
      moveHead(SERVO_HAPPY);
      beep(1318, 80);
      break;

    case SLEEPY:
      lcd.print("EMO: SLEEPY  -.-");
      lcd.setCursor(0, 1);
      lcd.print("Waiting for you");
      moveHead(SERVO_SLEEPY);
      break;
  }
}

void moveHead(int angle) {
  angle = constrain(angle, 40, 140);
  headServo.write(angle);
  lastServoAngle = angle;
}

void beep(unsigned int frequency, unsigned int durationMs) {
  // Comment out this function call in setEmotion() if using a passive
  // buzzer is not part of your build. A passive buzzer is recommended.
  tone(BUZZER_PIN, frequency, durationMs);
}
