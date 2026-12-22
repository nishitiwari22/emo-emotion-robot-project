"""
EMO Voice Controller
Run on a laptop connected to the Arduino by USB.
Speech recognition uses Google's online speech-recognition service through
the SpeechRecognition package. Internet is required for voice recognition.
A typed-command fallback is included.

Install:
    python -m pip install -r requirements.txt

Run (Windows example):
    python emo_voice_controller.py --port COM6

Find available serial ports:
    python emo_voice_controller.py --list-ports

Commands recognised:
    hello, happy, sad, calm, curious, excited, sleepy, dance, wave,
    cheer me up, how are you, good night, reset

Privacy note:
Audio is sent to Google's speech-recognition service for transcription when
using the microphone mode. Do not use this mode for private conversations or
recordings without appropriate consent. This script does not save audio files.
"""

import argparse
import sys
import time

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    print("Missing pyserial. Run: python -m pip install pyserial")
    raise SystemExit(1)

try:
    import speech_recognition as sr
except ImportError:
    sr = None

PHRASE_MAP = {
    "hello": "HELLO",
    "hi emo": "HELLO",
    "wave": "WAVE",
    "happy": "HAPPY",
    "make yourself happy": "HAPPY",
    "how are you": "HOW ARE YOU",
    "thank you": "THANK YOU",
    "sad": "SAD",
    "i am sad": "I AM SAD",
    "cheer me up": "CHEER ME UP",
    "calm": "CALM",
    "please be calm": "PLEASE BE CALM",
    "curious": "CURIOUS",
    "what is that": "WHAT IS THAT",
    "excited": "EXCITED",
    "let's play": "LET'S PLAY",
    "lets play": "LET'S PLAY",
    "dance": "DANCE",
    "sleepy": "SLEEPY",
    "good night": "GOOD NIGHT",
    "reset": "RESET",
    "neutral": "NEUTRAL",
}

def list_serial_ports():
    ports = list(list_ports.comports())
    if not ports:
        print("No serial ports found. Connect the Arduino with a USB data cable.")
        return
    print("Available serial ports:")
    for port in ports:
        print(f"  {port.device} - {port.description}")

def normalise_phrase(text):
    cleaned = text.lower().strip()
    for phrase, command in PHRASE_MAP.items():
        if cleaned == phrase or phrase in cleaned:
            return command
    return None

def send_command(connection, command):
    connection.write((command + "\n").encode("utf-8"))
    connection.flush()
    print(f"Sent to EMO: {command}")

def typed_mode(connection):
    print("\nTyped mode active. Type a command, or 'quit' to exit.")
    print("Examples: hello | happy | sad | calm | dance | good night")
    while True:
        try:
            phrase = input("\nYou: ").strip()
        except (EOFError, KeyboardInterrupt):
            break
        if phrase.lower() in {"quit", "exit"}:
            break
        command = normalise_phrase(phrase)
        if command:
            send_command(connection, command)
        else:
            print("Command not recognised. Try: hello, happy, sad, calm, dance, wave.")

def voice_mode(connection):
    if sr is None:
        print("SpeechRecognition is not installed. Use typed mode or install requirements.")
        typed_mode(connection)
        return

    recognizer = sr.Recognizer()
    recognizer.pause_threshold = 0.7

    print("\nVoice mode active.")
    print("Speak a short command such as 'Hello EMO', 'Dance', or 'I am sad'.")
    print("Say 'stop listening' to return to the menu.")
    print("Note: internet is required for online speech recognition.")

    try:
        microphone = sr.Microphone()
    except Exception as exc:
        print(f"Microphone setup failed: {exc}")
        print("Check microphone permissions and PyAudio installation.")
        typed_mode(connection)
        return

    with microphone as source:
        print("Calibrating microphone for background noise...")
        recognizer.adjust_for_ambient_noise(source, duration=1)

    while True:
        try:
            with microphone as source:
                print("\nListening...")
                audio = recognizer.listen(source, timeout=6, phrase_time_limit=4)
            phrase = recognizer.recognize_google(audio, language="en-IN")
            print(f"You said: {phrase}")

            if "stop listening" in phrase.lower():
                print("Returning to menu.")
                break

            command = normalise_phrase(phrase)
            if command:
                send_command(connection, command)
            else:
                print("I did not match that phrase to a command. Try 'hello', 'happy', 'sad' or 'dance'.")

        except sr.WaitTimeoutError:
            print("No speech detected. Try again.")
        except sr.UnknownValueError:
            print("Speech was unclear. Please try again.")
        except sr.RequestError as exc:
            print(f"Speech service/network error: {exc}")
            print("Check internet access. You can switch to typed mode.")
            break
        except KeyboardInterrupt:
            break

def main():
    parser = argparse.ArgumentParser(description="Voice and typed controller for EMO robot")
    parser.add_argument("--port", help="Arduino serial port, e.g. COM6 or /dev/ttyACM0")
    parser.add_argument("--baud", type=int, default=9600)
    parser.add_argument("--list-ports", action="store_true")
    args = parser.parse_args()

    if args.list_ports:
        list_serial_ports()
        return

    port = args.port
    if not port:
        list_serial_ports()
        port = input("\nEnter Arduino port (example COM6): ").strip()

    if not port:
        print("No port selected.")
        return

    print(f"Connecting to {port} at {args.baud} baud...")
    try:
        connection = serial.Serial(port, args.baud, timeout=1)
    except Exception as exc:
        print(f"Could not open serial port: {exc}")
        print("Close Arduino Serial Monitor/Plotter and check the port name.")
        return

    # Opening serial usually resets an Uno; allow it to restart.
    time.sleep(2)
    print("Connected to EMO.")

    try:
        while True:
            print("\nChoose control mode:")
            print("1. Voice commands")
            print("2. Type commands (works without internet)")
            print("3. List serial ports")
            print("4. Quit")
            choice = input("Select 1-4: ").strip()

            if choice == "1":
                voice_mode(connection)
            elif choice == "2":
                typed_mode(connection)
            elif choice == "3":
                list_serial_ports()
            elif choice == "4":
                break
            else:
                print("Please select 1, 2, 3 or 4.")
    except KeyboardInterrupt:
        pass
    finally:
        connection.close()
        print("Disconnected from EMO.")

if __name__ == "__main__":
    main()
