import json

import requests
import serial

API = "http://localhost:8080"
SERIAL_URL = "rfc2217://localhost:4000"


def main():
    # Start the Wokwi simulation before running this script.
    with serial.serial_for_url(SERIAL_URL, baudrate=9600, timeout=1) as ser:
        print("Connected to Wokwi serial. Waiting for data...", flush=True)

        while True:
            line = ser.readline().decode(errors="ignore").strip()
            if not line:
                continue

            # Forward sensor JSON to the existing Spring Boot endpoint.
            if line.startswith("{"):
                try:
                    data = json.loads(line)
                    response = requests.put(
                        API + "/api/sensors", json=data, timeout=5
                    )
                    response.raise_for_status()
                    print("Sensor sent:", data, flush=True)
                except (ValueError, requests.RequestException) as error:
                    print("Sensor error:", error, flush=True)

            # Forward actual RFID scans from the Arduino serial output.
            elif line.startswith("Card UID:"):
                uid = line.replace("Card UID:", "", 1).strip()
                try:
                    response = requests.post(
                        API + "/api/access-logs", json={"uid": uid}, timeout=5
                    )
                    response.raise_for_status()
                    print("Card sent:", uid, flush=True)
                except requests.RequestException as error:
                    print("Card error:", error, flush=True)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\nBridge stopped.", flush=True)
    except serial.SerialException as error:
        print("Serial connection failed:", error, flush=True)
        print("Start Wokwi in VS Code, then run this script again.", flush=True)
        raise SystemExit(1)
