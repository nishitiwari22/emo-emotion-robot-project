# EMO v2 – Emotion-Aware Interactive Robot

A classroom-friendly AI + robotics project with expressive head and arms, proximity sensing, button feedback and laptop-based voice interaction.

## What EMO can do
- Show six programmed expressions: happy, sad, calm, curious, excited and sleepy.
- Tilt its head with a servo.
- Move two arms to wave, celebrate, droop or take a curious pose.
- React to a nearby object/person using an ultrasonic sensor.
- Respond to three physical mood buttons.
- Listen to simple spoken commands through a laptop microphone.
- Accept typed commands if microphone setup or internet is unavailable.

**Important distinction:** EMO simulates emotional expression. It does not experience emotions or reliably identify what a human truly feels. The first version is rule-based, not a trained emotion-recognition model.

## Folder map
- `01_Arduino_Code/` – Arduino v2 sketch.
- `02_Diagrams_and_Images/` – concept, wiring and decision flow images.
- `03_Teacher_Guide/` – lesson plan, concepts and classroom demonstration.
- `04_Student_Worksheet/` – observation and critical-thinking activity.
- `05_Testing_and_Troubleshooting/` – test checklist and fixes.
- `06_Voice_Interaction_Python/` – Python microphone/typed controller and setup instructions.

## Hardware
- Arduino Uno or Nano
- HC-SR04 ultrasonic sensor
- 16x2 I2C LCD
- 3 x SG90 servos (head, left arm, right arm)
- 3 push buttons
- Optional passive buzzer
- Laptop with microphone for voice interaction
- Separate regulated 5V servo supply (recommended)

## Wiring summary (Uno)
| Component | Uno pin |
|---|---|
| Happy / Sad / Calm buttons | D2 / D3 / D4 to GND |
| Optional buzzer | D5 |
| Head servo signal | D6 |
| Left arm servo signal | D7 |
| Right arm servo signal | D8 |
| HC-SR04 TRIG / ECHO | D9 / D10 |
| LCD SDA / SCL | A4 / A5 |

LCD VCC → 5V, GND → GND. HC-SR04 VCC → 5V, GND → GND.
All grounds must be connected together, including external servo supply GND.

**Servo power warning:** Do not power three servos from the Arduino 5V pin. Use a regulated 5V supply with sufficient current (for three small SG90 servos, choose a supply rated for at least 2A; more headroom is helpful). Connect external supply GND to Arduino GND. Servo red wires go to external +5V; brown/black wires go to GND. Signals go to D6, D7 and D8. Start with servo horns detached or unloaded, then fit them after checking direction and travel.

## Build sequence
1. Assemble the basic electronics and upload `EMO_Emotion_Robot_v2.ino`.
2. Test the LCD, ultrasonic sensor and buttons before attaching servo horns.
3. Test the head servo, then each arm servo individually.
4. Mount the servos and lightweight cardboard/foam arms.
5. Run the Python voice controller using the steps in `06_Voice_Interaction_Python/README_VOICE_SETUP.md`.
6. Test voice commands; use typed mode if microphone dependencies are not ready.

## Voice technology and privacy
The Python controller sends recognised commands to Arduino over USB serial. Voice recognition uses Google's online speech-recognition service, so internet is required for microphone mode and audio is sent to that service for transcription. The script does not save audio files. Obtain consent before using microphones in class. Typed command mode works offline.

## Safety
Use low-voltage USB/5V power only. Keep fingers, hair and loose wires clear of moving servo horns. Use lightweight arms, limit mechanical resistance, and ask an adult to help with cutting/drilling/hot glue. Never connect servo power to a GPIO pin.
