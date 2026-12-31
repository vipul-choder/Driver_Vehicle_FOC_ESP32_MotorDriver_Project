"""
gear_sender.py
Sends a gear request (N, D or R) to the STM32 Nucleo-F411RE over USB serial.
The STM32 parses lines like "GN\n", "GD\n", "GR\n" and feeds the gear selector model.

Setup:
    pip install pyserial
    Use the ST-LINK's COM port (Device Manager: "STMicroelectronics STLink Virtual COM Port").
    Close any other serial monitor first (only one program can use the port).
"""

import sys
import time
import threading

import serial

PORT = "COM6"        # change to the ST-LINK Virtual COM Port of your Nucleo
BAUD = 115200        # must match USART2 in CubeMX
MSG_RASTER = 0.1     # gear request is sent every 100 ms (heartbeat)
VALID_GEARS = ("N", "D", "R")

current_gear = "N"   # shared between the two threads; start in Neutral (safe state)
running = False      # tells the heartbeat thread when to stop


def heartbeat(ser):
    while running:
        ser.write(f"G{current_gear}\n".encode())
        time.sleep(MSG_RASTER)


def read_reply(ser):
    time.sleep(0.1)  # give the board a moment to answer
    data = ser.read(ser.in_waiting or 1).decode(errors="ignore").strip()
    if data:
        print("Board:", data)


def main():
    global current_gear, running
    try:
        ser = serial.Serial(PORT, BAUD, timeout=0.1)
    except serial.SerialException as e:
        print(f"Could not open {PORT}: {e}")
        print("Check the port name and close any other serial monitor.")
        sys.exit(1)

    print(f"Connected to {PORT}.")
    time.sleep(0.5)            # the STM32 doesn't reset on connect, a short pause is enough
    ser.reset_input_buffer()

    print("Type a gear: N (neutral), D (drive), R (reverse), or 'q' to quit.")

    t = threading.Thread(target=heartbeat, args=(ser,), daemon=True)
    running = True
    t.start()

    try:
        while True:
            text = input("Gear> ").strip().upper()

            if text in ("Q", "QUIT", "EXIT"):
                break

            if text not in VALID_GEARS:
                print("Please type N, D or R")
                continue

            current_gear = text          # one write, already checked
            print(f"Requesting {current_gear}")
            read_reply(ser)

    except KeyboardInterrupt:
        print()  # Ctrl+C pressed

    finally:
        running = False
        t.join()
        ser.write(b"GN\n")            # always leave in Neutral
        ser.close()
        print("Sent Neutral, port closed.")


if __name__ == "__main__":
    main()