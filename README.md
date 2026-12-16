# MediVault

MediVault is a smart medicine cabinet. An Arduino Uno (running in the Wokwi simulator) reads temperature and humidity from a DHT22 sensor, keeps the cabinet locked with a servo, and unlocks it only when an authorized RFID card is scanned. A switch on the door tells the Arduino whether it is open or closed. A Spring Boot backend stores all this data, and a web dashboard shows the live readings, alerts, the RFID access log and the medicine inventory.

```
Arduino (Wokwi) -> serial_bridge.py -> Spring Boot backend -> web dashboard
```

## Circuit diagram

![MediVault wiring diagram](docs/medivault-circuit-diagram.png)

## What to install

- JDK 17 or newer (use the version set in `pom.xml`). You don't need Maven separately because the project has `mvnw`.
- Python 3.8 or newer, plus the two packages the bridge uses: `python -m pip install pyserial requests`
- VS Code with the PlatformIO IDE and Wokwi for VS Code extensions. Wokwi needs a free license, which you get from `F1` > Wokwi: Request a New License.
- Any web browser.

PlatformIO downloads the Arduino libraries by itself from `platformio.ini`.

## How to run

Follow the steps in this order.

1. Start the backend:
   ```
   cd Backend\medivault-backend\medivault-backend
   .\mvnw spring-boot:run
   ```
2. Build the firmware in VS Code with the PlatformIO Build button (or run `pio run`).
3. Start the simulation with `F1` > Wokwi: Start Simulator.
4. Once the simulation is running, start the bridge:
   ```
   python serial_bridge.py
   ```
5. Open `Frontend/index.html` in your browser. The status at the top should say Connected.

In the simulation, click the RFID module and pick the blue card (`01 02 03 04`) to unlock the cabinet. The slide switch works as the door, and clicking the DHT22 lets you change the temperature and humidity.

## Changes needed for real hardware

Since this project only runs in a simulator, a few things have to change for a real build.

Code:

| File | What to change |
|---|---|
| `serial_bridge.py` | Replace `SERIAL_URL = "rfc2217://localhost:4000"` with the Arduino's COM port, for example `"COM3"`. |
| `main.cpp` | Put your real card's UID in `authorizedUID`. You can read it with the MFRC522 ReadNUID example. |
| `AccessLogService.java` | Set `authorizedUID` to the same UID, for example `"A3 5F 12 9C"`. |
| `main.cpp` | Check the LCD address (`0x27` or `0x3F`) and adjust the servo angles (`write(0)` and `write(90)`) to suit your lock. |
| `main.cpp` | If your buzzer is an active one, use `digitalWrite()` instead of `tone()` and `noTone()`. |

Upload the code with `pio run -t upload` instead of starting Wokwi. Close the Serial Monitor before running `serial_bridge.py`, because only one program can use the COM port at a time.

Hardware:

- The RC522 RFID reader only works at 3.3 V. Use a level shifter or voltage dividers on its SCK, MOSI, SDA and RST lines.
- Power the servo from a separate 5 V supply and connect its ground to the Arduino ground.
- Use a magnetic reed switch for the door, wired so it is closed when the door is shut.
- A bare DHT22 needs a 10 kΩ pull-up resistor between the data pin and VCC.
