# Teacher Guide – EMO v2

## Learning outcomes
Students will:
1. identify sensors, actuators, controllers and human-computer interfaces;
2. trace input → processing → output;
3. explain rule-based decision-making and speech-to-command mapping;
4. observe how a robot can express a programmed state using display, sound and movement;
5. distinguish simulated emotional expression from genuine human emotion;
6. understand serial communication between Python on a computer and an Arduino.

## Recommended lesson flow (2 sessions)
### Session 1 – Robot body and expressions (60–75 min)
- Introduce the LCD, ultrasonic sensor, buttons and three servos.
- Assemble and test the electronics.
- Upload `EMO_Emotion_Robot_v2.ino`.
- Demonstrate happy, sad, curious, excited, calm and sleepy.
- Ask students to identify which output changes for each state.

### Session 2 – Voice interaction (45–60 min)
- Explain microphone → speech recognition → phrase mapping → serial command.
- Install Python packages using the voice setup guide.
- Upload the Arduino sketch and close Serial Monitor.
- Run the Python controller.
- Test “Hello EMO”, “Dance”, “I am sad”, “How are you” and “Good night”.
- Compare voice interaction with typed commands.

## AI and robotics explanation
This project combines several disciplines:
- **Robotics:** physical body, servo actuators, sensor, power and movement.
- **Embedded programming:** Arduino reads inputs and controls hardware.
- **AI-related interaction:** speech recognition converts spoken language into text; a phrase-mapping layer selects a response.
- **Decision logic:** a transparent set of rules maps inputs to behaviours.

The project is not a machine-learning emotion detector. It does not infer a person's internal emotional state. Speech recognition recognises words; the program then maps selected phrases to fixed responses. A person saying “I am sad” is not proof that a system can fully understand their feelings.

## Gesture design
- Happy: both arms raised.
- Sad/sleepy: both arms lowered.
- Curious: one arm raised.
- Excited: both arms lift in a brief celebration.
- Wave: alternating arm movement.
- Calm: arms return to neutral.

Servo angles depend on horn orientation and robot construction. Adjust the constants in the sketch carefully.

## Physical construction suggestion
Use a lightweight cardboard, foam-board or 3D-printed torso. Mount the head servo securely at the neck. Mount each arm servo at the shoulder and use lightweight craft sticks or foam arms. Leave space for the LCD and wiring. Keep the arms short and light to reduce servo load.

## Classroom questions
- Is a voice recogniser the same thing as an emotion recogniser?
- What if the recogniser hears the wrong word?
- Why should a microphone only be used with consent?
- Why does the Arduino need a separate power supply for several servos?
- What could make a robot's response inappropriate even if its code works correctly?

## Assessment
Ask students to draw the system as:
Microphone / buttons / ultrasonic sensor → Python or Arduino decision logic → serial message / LCD / servos / buzzer.
