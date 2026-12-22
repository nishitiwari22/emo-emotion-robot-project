# Testing and Troubleshooting – EMO v2

## Power and wiring checklist
- [ ] Arduino Uno/Nano selected and correct port chosen.
- [ ] `LiquidCrystal_I2C` installed.
- [ ] LCD SDA=A4, SCL=A5 on Uno/Nano.
- [ ] HC-SR04 TRIG=D9, ECHO=D10.
- [ ] Buttons connect D2/D3/D4 to GND (INPUT_PULLUP).
- [ ] Head servo signal D6.
- [ ] Left arm servo signal D7.
- [ ] Right arm servo signal D8.
- [ ] Three servos powered from a separate regulated 5V supply.
- [ ] External servo supply GND connected to Arduino GND.
- [ ] Servo horns are not blocked and arms are lightweight.

## First mechanical test
1. Disconnect or remove the servo horns.
2. Upload the sketch and power the servos.
3. Test each servo's movement without mechanical load.
4. If direction is reversed, adjust the corresponding UP/DOWN angle constants.
5. Power off before fitting the horns.
6. Re-test with lightweight arms. Never force a servo by hand while powered.

## Expected behaviour
- Startup: “Hello! I am EMO”.
- Button happy/sad/calm: corresponding expression and arm pose.
- Object within 25 cm: excited.
- Object from about 26–70 cm: curious.
- No interaction for 20 seconds: sleepy.
- Python voice command “Hello EMO”: happy expression and wave.
- Python voice command “Dance”: excited celebration gesture.
- Python voice command “Good night”: sleepy expression.

## Common problems
**Arduino resets when servos move**
Use a separate regulated 5V supply for the servos. Three servos can draw more current than the Uno can safely provide. Tie the external supply ground to Arduino ground.

**Servos buzz, jitter or get hot**
Remove mechanical load, check that arms are not jammed, verify stable 5V power, and reduce extreme angles. Disconnect power if a servo becomes hot.

**Arm moves in the wrong direction**
Servo horn orientation differs by build. Change `LEFT_ARM_UP`, `LEFT_ARM_DOWN`, `RIGHT_ARM_UP` and `RIGHT_ARM_DOWN` values. Test with horns detached first.

**LCD blank**
Adjust contrast potentiometer; try I2C address `0x3F` instead of `0x27`; verify A4/A5 and power.

**Python says COM port busy**
Close Arduino Serial Monitor and Serial Plotter. Only one program can normally own the serial port at a time.

**Python cannot find Arduino**
Run `python emo_voice_controller.py --list-ports`. Check Device Manager → Ports (COM & LPT), cable and driver.

**Voice mode fails**
Check internet and Windows microphone permissions. PyAudio may need a compatible installation. Use typed mode as a reliable fallback.

**Robot does not respond to Python**
Check that the v2 sketch is uploaded, serial speed is 9600, the correct COM port is selected, and Python has connected successfully.

## Safety
Low-voltage DC only. Do not power servos from Arduino I/O pins. Keep hair, fingers and loose wires away from moving arms. Use lightweight construction materials. Obtain consent before microphone use; online recognition sends audio to a speech service for transcription.
