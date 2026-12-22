/*
  EMO v2 - Emotion-Aware Interactive Robot
  Board: Arduino Uno / Nano (ATmega328P)

  Hardware:
  - HC-SR04 ultrasonic sensor
  - 16x2 I2C LCD
  - 3 x SG90 micro servos: head + left arm + right arm
  - 3 push buttons: happy, sad, calm
  - Optional passive buzzer

  Voice interaction:
  - Run the Python controller on a laptop with a microphone.
  - Python sends simple serial commands over USB.
  - The Arduino controls the LCD, head and arms.

  IMPORTANT:
  This is an emotion-SIMULATION teaching project. It does not feel emotions
  or infer a person's real emotional state. Voice commands are recognised
  as words/phrases and mapped to programmed responses.

  Libraries:
  - Servo (included with Arduino IDE)
  - LiquidCrystal_I2C (install via Library Manager)
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo headServo;
Servo leftArmServo;
Servo rightArmServo;

const byte TRIG_PIN = 9;
const byte ECHO_PIN = 10;
const byte HEAD_SERVO_PIN = 6;
const byte LEFT_ARM_PIN = 7;
const byte RIGHT_ARM_PIN = 8;
const byte BUZZER_PIN = 5;       // Optional passive buzzer
const byte HAPPY_BUTTON = 2;
const byte SAD_BUTTON = 3;
const byte CALM_BUTTON = 4;

const int NEAR_DISTANCE_CM = 25;
const int MID_DISTANCE_CM = 70;
const unsigned long IDLE_SLEEP_MS = 20000;
const unsigned long MANUAL_EMOTION_MS = 7000;
const unsigned long SENSOR_INTERVAL_MS = 250;

enum Emotion { HAPPY, SAD, CALM, CURIOUS, EXCITED, SLEEPY };

Emotion currentEmotion = SLEEPY;
unsigned long lastInteraction = 0;
unsigned long manualEmotionUntil = 0;
unsigned long lastSensorRead = 0;
unsigned long lastButtonTime = 0;
int lastDistance = -1;

const int HEAD_CENTER = 90;
const int HEAD_HAPPY = 115;
const int HEAD_SAD = 65;
const int HEAD_CURIOUS = 125;
const int HEAD_CALM = 90;
const int HEAD_SLEEPY = 70;

// Arm angles: adjust to match how your servo horns are mounted.
// If one arm moves in the opposite direction, swap its UP and DOWN values.
const int LEFT_ARM_DOWN = 35;
const int LEFT_ARM_NEUTRAL = 90;
const int LEFT_ARM_UP = 145;
const int RIGHT_ARM_DOWN = 145;
const int RIGHT_ARM_NEUTRAL = 90;
const int RIGHT_ARM_UP = 35;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(HAPPY_BUTTON, INPUT_PULLUP);
  pinMode(SAD_BUTTON, INPUT_PULLUP);
  pinMode(CALM_BUTTON, INPUT_PULLUP);

  Serial.begin(9600);

  headServo.attach(HEAD_SERVO_PIN);
  leftArmServo.attach(LEFT_ARM_PIN);
  rightArmServo.attach(RIGHT_ARM_PIN);

  poseNeutral();
  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hello! I am EMO");
  lcd.setCursor(0, 1);
  lcd.print("Talk to me!");
  beep(880, 100);

  lastInteraction = millis();
  delay(1000);
  setEmotion(CURIOUS);
}

void loop() {
  readSerialCommands();
  readButtons();

  if (millis() - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = millis();
    lastDistance = readDistanceCm();
    updateEmotionFromEnvironment();
  }
}

void readSerialCommands() {
  if (!Serial.available()) return;

  String command = Serial.readStringUntil('\n');
  command.trim();
  command.toUpperCase();

  if (command.length() == 0) return;

  lastInteraction = millis();
  manualEmotionUntil = millis() + MANUAL_EMOTION_MS;

  if (command == "HAPPY" || command == "THANK YOU" || command == "HOW ARE YOU") {
    setEmotion(HAPPY);
  } else if (command == "SAD" || command == "I AM SAD" || command == "CHEER ME UP") {
    setEmotion(SAD);
  } else if (command == "CALM" || command == "PLEASE BE CALM") {
    setEmotion(CALM);
  } else if (command == "CURIOUS" || command == "WHAT IS THAT") {
    setEmotion(CURIOUS);
  } else if (command == "EXCITED" || command == "LET'S PLAY") {
    setEmotion(EXCITED);
  } else if (command == "SLEEPY" || command == "GOOD NIGHT") {
    setEmotion(SLEEPY);
  } else if (command == "WAVE" || command == "HELLO") {
    setEmotion(HAPPY);
    waveArms();
  } else if (command == "DANCE") {
    setEmotion(EXCITED);
    celebrateArms();
  } else if (command == "RESET" || command == "NEUTRAL") {
    setEmotion(CALM);
    poseNeutral();
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("I heard you!");
    lcd.setCursor(0, 1);
    lcd.print("Try: hello/happy");
    poseNeutral();
  }
}

int readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1;
  return (int)(duration * 0.0343 / 2.0);
}

void readButtons() {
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
  if (millis() < manualEmotionUntil) return;

  if (lastDistance > 0 && lastDistance <= NEAR_DISTANCE_CM) {
    lastInteraction = millis();
    setEmotion(EXCITED);
  } else if (lastDistance > NEAR_DISTANCE_CM && lastDistance <= MID_DISTANCE_CM) {
    lastInteraction = millis();
    setEmotion(CURIOUS);
  } else if (millis() - lastInteraction >= IDLE_SLEEP_MS) {
    setEmotion(SLEEPY);
  } else {
    setEmotion(CALM);
  }
}

void setEmotion(Emotion nextEmotion) {
  if (currentEmotion == nextEmotion) {
    // Do not repeat a long gesture on every sensor polling cycle.
    return;
  }

  currentEmotion = nextEmotion;
  lcd.clear();
  lcd.setCursor(0, 0);

  switch (currentEmotion) {
    case HAPPY:
      lcd.print("EMO: HAPPY  ^_^");
      lcd.setCursor(0, 1);
      lcd.print("You made my day!");
      headServo.write(HEAD_HAPPY);
      applyArmPose(HAPPY);
      beep(1047, 90);
      break;

    case SAD:
      lcd.print("EMO: SAD     T_T");
      lcd.setCursor(0, 1);
      lcd.print("I am here for you");
      headServo.write(HEAD_SAD);
      applyArmPose(SAD);
      beep(440, 180);
      break;

    case CALM:
      lcd.print("EMO: CALM    -_-");
      lcd.setCursor(0, 1);
      lcd.print("Let's take a breath");
      headServo.write(HEAD_CALM);
      applyArmPose(CALM);
      break;

    case CURIOUS:
      lcd.print("EMO: CURIOUS o_o");
      lcd.setCursor(0, 1);
      lcd.print("What is that?");
      headServo.write(HEAD_CURIOUS);
      applyArmPose(CURIOUS);
      beep(784, 70);
      break;

    case EXCITED:
      lcd.print("EMO: EXCITED :D");
      lcd.setCursor(0, 1);
      lcd.print("Hello, friend!");
      headServo.write(HEAD_HAPPY);
      applyArmPose(EXCITED);
      beep(1318, 80);
      break;

    case SLEEPY:
      lcd.print("EMO: SLEEPY  -.-");
      lcd.setCursor(0, 1);
      lcd.print("Waiting for you");
      headServo.write(HEAD_SLEEPY);
      applyArmPose(SLEEPY);
      break;
  }
}

void applyArmPose(Emotion mood) {
  switch (mood) {
    case HAPPY:
      leftArmServo.write(LEFT_ARM_UP);
      rightArmServo.write(RIGHT_ARM_UP);
      break;
    case SAD:
    case SLEEPY:
      leftArmServo.write(LEFT_ARM_DOWN);
      rightArmServo.write(RIGHT_ARM_DOWN);
      break;
    case CURIOUS:
      leftArmServo.write(LEFT_ARM_UP);
      rightArmServo.write(RIGHT_ARM_NEUTRAL);
      break;
    case EXCITED:
      celebrateArms();
      break;
    case CALM:
    default:
      poseNeutral();
      break;
  }
}

void poseNeutral() {
  headServo.write(HEAD_CENTER);
  leftArmServo.write(LEFT_ARM_NEUTRAL);
  rightArmServo.write(RIGHT_ARM_NEUTRAL);
}

void waveArms() {
  for (byte i = 0; i < 2; i++) {
    leftArmServo.write(LEFT_ARM_UP);
    rightArmServo.write(RIGHT_ARM_NEUTRAL);
    delay(250);
    leftArmServo.write(LEFT_ARM_NEUTRAL);
    rightArmServo.write(RIGHT_ARM_UP);
    delay(250);
  }
  applyArmPose(HAPPY);
}

void celebrateArms() {
  leftArmServo.write(LEFT_ARM_UP);
  rightArmServo.write(RIGHT_ARM_UP);
  delay(250);
  leftArmServo.write(LEFT_ARM_NEUTRAL);
  rightArmServo.write(RIGHT_ARM_NEUTRAL);
  delay(180);
  leftArmServo.write(LEFT_ARM_UP);
  rightArmServo.write(RIGHT_ARM_UP);
}

void beep(unsigned int frequency, unsigned int durationMs) {
  tone(BUZZER_PIN, frequency, durationMs);
}
