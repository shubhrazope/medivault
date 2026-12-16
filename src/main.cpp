#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// ---------------- PIN CONFIGURATION ----------------

#define DHTPIN 2
#define DHTTYPE DHT22

#define DOOR_PIN 3
#define SERVO_PIN 4

#define GREEN_LED 5
#define YELLOW_LED 6
#define RED_LED 7

#define BUZZER 8

#define RFID_RST 9
#define RFID_SS 10

// ---------------- ENVIRONMENT LIMITS ----------------
// Demonstration values only.
// Actual medicine storage limits depend on manufacturer instructions.

#define MIN_TEMP 18.0
#define MAX_TEMP 30.0

#define MIN_HUMIDITY 30.0
#define MAX_HUMIDITY 60.0

// ---------------- COMPONENT OBJECTS ----------------

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2);

MFRC522 rfid(RFID_SS, RFID_RST);

Servo lockServo;

// ---------------- RFID AUTHENTICATION ----------------

// Authorized Blue Card UID: 01 02 03 04

const byte authorizedUID[] = {
    0x01, 0x02, 0x03, 0x04
};

// ---------------- LOCK VARIABLES ----------------

bool lockUnlocked = false;
bool doorOpenedDuringAccess = false;

unsigned long unlockStartTime = 0;

const unsigned long UNLOCK_TIMEOUT = 10000;

// ---------------- TIMER VARIABLES ----------------

unsigned long doorOpenTime = 0;

bool doorWasOpen = false;

unsigned long lastSensorRead = 0;
unsigned long lastStatusPrint = 0;
unsigned long lastLCDUpdate = 0;

// ---------------- SENSOR VARIABLES ----------------

float temperature = 0;
float humidity = 0;

bool sensorValid = false;

bool temperatureAlert = false;
bool humidityAlert = false;
bool environmentAlert = false;

// ---------------- ACCESS VARIABLES ----------------

String accessMessage = "";

unsigned long accessMessageUntil = 0;
unsigned long accessDeniedUntil = 0;

// ---------------- RFID CHECK FUNCTION ----------------

bool isAuthorizedCard()
{
    if (rfid.uid.size != sizeof(authorizedUID))
    {
        return false;
    }

    for (byte i = 0; i < sizeof(authorizedUID); i++)
    {
        if (rfid.uid.uidByte[i] != authorizedUID[i])
        {
            return false;
        }
    }

    return true;
}

// ================= SETUP =================

void setup()
{
    Serial.begin(9600);

    dht.begin();

    pinMode(DOOR_PIN, INPUT_PULLUP);

    pinMode(GREEN_LED, OUTPUT);
    pinMode(YELLOW_LED, OUTPUT);
    pinMode(RED_LED, OUTPUT);

    pinMode(BUZZER, OUTPUT);

    // Initialize LCD

    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print("MediVault");

    lcd.setCursor(0, 1);
    lcd.print("Starting...");

    delay(2000);

    lcd.clear();

    // Initialize RFID

    SPI.begin();
    rfid.PCD_Init();

    // Initialize Servo

    lockServo.attach(SERVO_PIN);
    lockServo.write(0);

    Serial.println("===== MediVault Started =====");
    Serial.println("RFID Authentication Ready");
    Serial.println("Cabinet Locked");
}

// ================= MAIN LOOP =================

void loop()
{
    unsigned long currentTime = millis();

    // ----------------------------------------
    // 1. DOOR DETECTION
    // ----------------------------------------

    bool doorOpen = digitalRead(DOOR_PIN) == HIGH;

    if (doorOpen && !doorWasOpen)
    {
        doorOpenTime = currentTime;

        Serial.println("Door opened!");
    }

    if (!doorOpen && doorWasOpen)
    {
        Serial.println("Door closed!");
    }

    doorWasOpen = doorOpen;

    // ----------------------------------------
    // 2. RFID AUTHENTICATION
    // ----------------------------------------

    if (rfid.PICC_IsNewCardPresent() &&
        rfid.PICC_ReadCardSerial())
    {
        Serial.print("Card UID: ");

        for (byte i = 0; i < rfid.uid.size; i++)
        {
            Serial.print(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
            Serial.print(rfid.uid.uidByte[i], HEX);
            Serial.print(" ");
        }

        Serial.println();

        if (isAuthorizedCard())
        {
            Serial.println("ACCESS GRANTED");

            accessMessage = "ACCESS GRANTED";

            if (!lockUnlocked)
            {
                lockServo.write(90);

                lockUnlocked = true;

                doorOpenedDuringAccess = false;

                unlockStartTime = currentTime;

                Serial.println("Cabinet Unlocked");
            }
        }
        else
        {
            Serial.println("ACCESS DENIED");

            accessMessage = "ACCESS DENIED";

            accessDeniedUntil = currentTime + 1000;
        }

        accessMessageUntil = currentTime + 2000;

        rfid.PICC_HaltA();
        rfid.PCD_StopCrypto1();
    }

    // ----------------------------------------
    // 3. AUTOMATIC DOOR-CLOSE LOCKING
    // ----------------------------------------

    if (lockUnlocked)
    {
        doorOpen = digitalRead(DOOR_PIN) == HIGH;

        if (doorOpen)
        {
            doorOpenedDuringAccess = true;
        }

        // Lock after the cabinet door closes

        if (doorOpenedDuringAccess && !doorOpen)
        {
            lockServo.write(0);

            lockUnlocked = false;
            doorOpenedDuringAccess = false;

            Serial.println("Cabinet Locked");
        }

        // Safety timeout if door is never opened

        else if (!doorOpenedDuringAccess &&
                 currentTime - unlockStartTime >= UNLOCK_TIMEOUT)
        {
            lockServo.write(0);

            lockUnlocked = false;

            Serial.println("Access Timeout");
            Serial.println("Cabinet Locked");
        }
    }

    // ----------------------------------------
    // 4. TEMPERATURE AND HUMIDITY MONITORING
    // ----------------------------------------

    if (currentTime - lastSensorRead >= 2000)
    {
        lastSensorRead = currentTime;

        temperature = dht.readTemperature();
        humidity = dht.readHumidity();

        sensorValid = !isnan(temperature) && !isnan(humidity);

        if (sensorValid)
        {
            temperatureAlert =
                temperature < MIN_TEMP ||
                temperature > MAX_TEMP;

            humidityAlert =
                humidity < MIN_HUMIDITY ||
                humidity > MAX_HUMIDITY;

            environmentAlert =
                temperatureAlert || humidityAlert;

            Serial.print("Temperature: ");
            Serial.print(temperature);
            Serial.println(" C");

            Serial.print("Humidity: ");
            Serial.print(humidity);
            Serial.println(" %");
            // Send sensor data to Spring Boot through serial bridge

Serial.print("{\"temperature\":");
Serial.print(temperature, 2);

Serial.print(",\"humidity\":");
Serial.print(humidity, 2);

Serial.print(",\"doorStatus\":\"");
Serial.print(doorOpen ? "OPEN" : "CLOSED");

Serial.print("\",\"lockStatus\":\"");
Serial.print(lockUnlocked ? "UNLOCKED" : "LOCKED");

Serial.println("\"}");
        }
        else
        {
            Serial.println("DHT Sensor Error!");
        }
    }

    // ----------------------------------------
    // 5. DOOR OPEN ALERT
    // ----------------------------------------

    bool doorAlarm = doorOpen &&
                     (currentTime - doorOpenTime >= 5000);

    // ----------------------------------------
    // 6. ACCESS DENIED TIMER
    // ----------------------------------------

    bool accessDeniedActive =
        currentTime < accessDeniedUntil;

    // ----------------------------------------
    // 7. LED AND BUZZER CONTROL
    // ----------------------------------------

    bool mainAlarm =
        !sensorValid || environmentAlert || doorAlarm;

    if (mainAlarm || accessDeniedActive)
    {
        digitalWrite(RED_LED, HIGH);
        digitalWrite(YELLOW_LED, LOW);
        digitalWrite(GREEN_LED, LOW);

        tone(BUZZER, 1000);
    }
    else if (doorOpen)
    {
        digitalWrite(RED_LED, LOW);
        digitalWrite(YELLOW_LED, HIGH);
        digitalWrite(GREEN_LED, LOW);

        noTone(BUZZER);
    }
    else
    {
        digitalWrite(RED_LED, LOW);
        digitalWrite(YELLOW_LED, LOW);
        digitalWrite(GREEN_LED, HIGH);

        noTone(BUZZER);
    }

    // ----------------------------------------
    // 8. SERIAL STATUS
    // ----------------------------------------

    if (currentTime - lastStatusPrint >= 3000)
    {
        lastStatusPrint = currentTime;

        Serial.print("Door Status: ");
        Serial.println(doorOpen ? "OPEN" : "CLOSED");

        Serial.print("Lock Status: ");
        Serial.println(lockUnlocked ? "UNLOCKED" : "LOCKED");
    }

    // ----------------------------------------
    // 9. LCD DISPLAY
    // ----------------------------------------

    if (currentTime - lastLCDUpdate >= 500)
    {
        lastLCDUpdate = currentTime;

        lcd.clear();

        if (currentTime < accessMessageUntil)
        {
            lcd.setCursor(0, 0);
            lcd.print(accessMessage);
        }
        else
        {
            lcd.setCursor(0, 0);

            if (sensorValid)
            {
                lcd.print("T:");
                lcd.print(temperature, 1);
                lcd.print("C H:");
                lcd.print(humidity, 0);
                lcd.print("%");
            }
            else
            {
                lcd.print("Sensor Error");
            }

            lcd.setCursor(0, 1);

            lcd.print("Door:");

            lcd.print(doorOpen ? "OPEN" : "CLOSED");

            lcd.print(" ");

            lcd.print(lockUnlocked ? "UNLOCK" : "LOCK");
        }
    }
}
