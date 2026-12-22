# Voice Interaction Setup

## What happens
Laptop microphone → Python speech recognition → mapped command → USB serial message → Arduino → LCD/head/arms.

## Install on Windows
1. Install Python 3.10 or newer and tick **Add Python to PATH** during setup.
2. Open Command Prompt in this folder.
3. Run:
   `python -m pip install -r requirements.txt`
4. If PyAudio installation fails, try:
   `python -m pip install pipwin`
   `pipwin install pyaudio`
   If that still fails, use typed mode (the robot's voice-independent controls still work) or install a compatible PyAudio wheel for your Python version.
5. Connect Arduino by a USB data cable.
6. Upload `EMO_Emotion_Robot_v2.ino` first.
7. Close Arduino Serial Monitor and Serial Plotter.
8. Find the port:
   `python emo_voice_controller.py --list-ports`
9. Start the app, replacing COM6 with your Arduino port:
   `python emo_voice_controller.py --port COM6`
10. Choose option 1 for voice or 2 for typed commands.

## Voice command examples
- “Hello EMO” → waves and greets.
- “Dance” → celebration movement.
- “I am sad” → EMO displays its programmed sad/supportive response.
- “How are you” → happy response.
- “Good night” → sleepy response.
- “Calm” → neutral/calm pose.

The recogniser uses Google's online speech recognition and therefore needs internet. The script does not save audio, but audio is sent to the recognition service for transcription. Use only with appropriate consent. Typed mode is local and does not need internet.

## Troubleshooting
- **Access denied / port busy:** close Arduino IDE Serial Monitor/Plotter and other serial apps.
- **No port listed:** use a USB data cable, check Device Manager → Ports (COM & LPT), and install the board's USB driver if needed.
- **Voice does not hear:** check Windows microphone privacy settings and select the correct input device in Windows.
- **PyAudio error:** see step 4; use typed mode as a fallback.
- **No response from robot:** check that the Arduino sketch is uploaded, baud rate is 9600, and Python is using the same COM port.
