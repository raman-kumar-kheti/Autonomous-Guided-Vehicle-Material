import serial
import time
import sys

port = '/dev/ttyUSB0'
baud = 115200

try:
    s = serial.Serial(port, baud)
except Exception as e:
    print(f"Error opening {port}: {e}")
    sys.exit(1)

print("Forcing ESP32 Hardware Reset via DTR/RTS...")
# ESP32 Reset sequence
s.setDTR(False)
s.setRTS(True)
time.sleep(0.1)
s.setDTR(True)
s.setRTS(False)
time.sleep(0.1)
s.setDTR(False)
s.setRTS(False)

print(f"Listening on {port} at {baud} baud. Press Ctrl+C to exit.\n")
print("-" * 50)

try:
    while True:
        if s.in_waiting > 0:
            line = s.readline()
            print(line.decode('utf-8', errors='replace').strip())
except KeyboardInterrupt:
    print("\nExiting...")
    s.close()
