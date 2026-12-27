"""
speed_sender.py
Sends a target velocity (rad/s) to the SparkFun IoT Motor Driver over USB serial.
The Arduino sketch uses SimpleFOC's Commander, which understands "T<value>\n".

Setup:
    pip install pyserial
    Close the Arduino Serial Monitor / Plotter first (only one program can use the port).
"""

import sys
import time
import threading

import serial

PORT = "COM4"        # change to your board's port (Arduino IDE: Tools -> Port)
BAUD = 115200        # must match Serial.begin() in the sketch
MAX_SPEED = 20.0     # rad/s, safety limit for the gimbal motor
MSG_RASTER = 0.1     # Serial Msg from Python should be sent every 100ms 

current_position = 0.0  # The target position command which is shared between the two threads
running = False       # The flag which would tell when the heartbeat of the serial message should stop

def heartbeat(ser):
    while running:
        ser.write(f"T{current_position}\n".encode())
        time.sleep(MSG_RASTER)

def read_reply(ser):
    time.sleep(0.1)  # give the board a moment to answer
    data = ser.read(ser.in_waiting or 1).decode(errors="ignore").strip()
    if data:
        print("Board:", data)


def main():
    global current_position, running
    try:
        ser = serial.Serial(PORT, BAUD, timeout=0.1)
    except serial.SerialException as e:
        print(f"Could not open {PORT}: {e}")
        print("Check the port name and close the Arduino Serial Monitor.")
        sys.exit(1)

    print(f"Connected to {PORT}. Waiting for the board to restart...")
    time.sleep(2)              # opening the port resets the ESP32
    ser.reset_input_buffer()   # throw away the startup messages

    print(f"Type a target speed in rad/s (-{MAX_SPEED} to {MAX_SPEED}), or 'q' to quit.")

    t = threading.Thread(target = heartbeat, args =(ser,), daemon = True)
    running = True
    t.start()
    
    try:    
        while True:
            text = input("Position> ").strip()

            if text.lower() in ("q", "quit", "exit"):
                break

            try:
                current_position = float(text)
            except ValueError:
                print("Please enter a number, e.g. 5 or -3")
                continue

            if abs(current_position) > MAX_SPEED:
                current_position = MAX_SPEED if current_position > 0 else -MAX_SPEED
                print(f"Limited to {current_position} rad/s")
                
            read_reply(ser)

    except KeyboardInterrupt:
        print()  # Ctrl+C pressed

    finally:
        running = False
        t.join()
        ser.write(f"T{0}\n".encode())     # always stop the motor when leaving
        ser.close()
        print("Motor stopped, port closed.")


if __name__ == "__main__":
    
    main()
    