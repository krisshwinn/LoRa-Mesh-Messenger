#include <ArduinoJson.h>
#include <TinyGPS++.h>
#include <heltec.h>
#include "config.h"

// GPS Module
TinyGPSPlus gps;
HardwareSerial gpsSerial(1);

String lastMessage = "";
uint32_t messageSequenceNumber = 0;
unsigned long lastActivityTime = 0;
const unsigned long INACTIVITY_TIMEOUT_MS = 30000; // 30 seconds

// Function Prototypes
void setup();
void loop();
void sendMessage(String text, String to = "ALL");
void handleReceivedMessage(String message);
String getLocation();
void displayMessage(String message);
void displayLastMessage();
void displayStatus();
float getBatteryVoltage();
void enterSleepMode();
void checkButton();

void setup() {
  // Initialize Serial
  Serial.begin(115200);

  // Initialize OLED and LoRa
  Heltec.begin(true /*DisplayEnable Enable*/, true /*LoRa Enable*/, true /*Serial Enable*/);
  Heltec.display->drawString(0, 0, "Initializing...");
  Heltec.display->display();

  // Configure LoRa
  Heltec.LoRa.setFrequency((long)LORA_FREQUENCY * 1000000); // Heltec library uses Hz
  Heltec.LoRa.setSpreadingFactor(LORA_SPREADING_FACTOR);
  Heltec.LoRa.setSignalBandwidth(125E3);
  Heltec.LoRa.setCodingRate4(LORA_CODING_RATE);
  Heltec.LoRa.setTxPower(LORA_OUTPUT_POWER);
  Heltec.LoRa.enableCrc();

  // Initialize GPS
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17); // RX, TX

  // Initialize Button
  pinMode(0, INPUT_PULLUP);

  Serial.println("Initialization complete.");
  Heltec.display->clear();
  Heltec.display->drawString(0, 0, "ID: " + String(DEVICE_ID));
  Heltec.display->drawString(0, 15, "1x: Last Msg");
  Heltec.display->drawString(0, 27, "2x: Status");
  Heltec.display->drawString(0, 39, "Hold: Send Ping");
  Heltec.display->display();

  lastActivityTime = millis();
}

void loop() {
  // Handle GPS
  while (gpsSerial.available() > 0) {
    if (gps.encode(gpsSerial.read())) {
      lastActivityTime = millis();
    }
  }

  // Check for button presses
  checkButton();

  // Check for incoming LoRa messages
  int packetSize = Heltec.LoRa.parsePacket();
  if (packetSize) {
    String receivedMessage = "";
    while (Heltec.LoRa.available()) {
      receivedMessage += (char)Heltec.LoRa.read();
    }
    handleReceivedMessage(receivedMessage);
  }

  // Enter sleep mode if inactive
  if (millis() - lastActivityTime > INACTIVITY_TIMEOUT_MS) {
    enterSleepMode();
  }
}

// Define a set to store received message IDs
#include <set>
std::set<String> receivedMessageIDs;

void rebroadcast(String message) {
  Heltec.LoRa.beginPacket();
  Heltec.LoRa.print(message);
  Heltec.LoRa.endPacket();
}

void sendMessage(String text, String to = "ALL") {
  Heltec.display->clear();
  Heltec.display->drawString(0, 0, "Sending...");
  Heltec.display->display();

  StaticJsonDocument<256> doc;
  String jsonMessage;

  messageSequenceNumber++;
  String messageId = String(DEVICE_ID) + "-" + String(messageSequenceNumber);

  doc["id"] = messageId;
  doc["from"] = DEVICE_ID;
  doc["to"] = to;
  doc["text"] = text;
  doc["loc"] = getLocation();
  doc["hops"] = 1;
  doc["time"] = millis();

  serializeJson(doc, jsonMessage);

  Heltec.LoRa.beginPacket();
  Heltec.LoRa.print(jsonMessage);
  Heltec.LoRa.endPacket();

  Heltec.display->clear();
  Heltec.display->drawString(0, 0, "Sent!");
  Heltec.display->drawString(0, 15, text);
  Heltec.display->display();
  delay(1000);
}

void handleReceivedMessage(String message) {
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, message);

  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.c_str());
    return;
  }

  String id = doc["id"];

  lastActivityTime = millis();

  // If we've already received this message, ignore it
  if (receivedMessageIDs.count(id)) {
    return;
  }

  // Add the message ID to our set of received messages
  receivedMessageIDs.insert(id);

  lastMessage = message;
  displayMessage(message);

  int hops = doc["hops"];
  String to = doc["to"];

  if (to != DEVICE_ID && hops < MAX_HOPS) {
    doc["hops"] = hops + 1;
    String rebroadcastMessage;
    serializeJson(doc, rebroadcastMessage);
    rebroadcast(rebroadcastMessage);
  }
}

String getLocation() {
  if (gps.location.isValid()) {
    return String(gps.location.lat(), 6) + "," +
           String(gps.location.lng(), 6);
  }
  return "NO_GPS";
}

void displayMessage(String message) {
  Heltec.display->clear();

  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, message);

  if (error) {
    Heltec.display->drawString(0, 0, "JSON Error");
    Heltec.display->display();
    return;
  }

  String from = doc["from"];
  String text = doc["text"];
  int rssi = Heltec.LoRa.packetRssi();

  Heltec.display->drawString(0, 0, "From: " + from);
  Heltec.display->drawString(0, 12, "Msg:  " + text);
  Heltec.display->drawString(0, 24, "RSSI: " + String(rssi) + "dBm");
  Heltec.display->display();
}

void displayLastMessage() {
  if (lastMessage != "") {
    displayMessage(lastMessage);
  } else {
    Heltec.display->clear();
    Heltec.display->drawString(0, 0, "No messages yet");
    Heltec.display->drawString(0, 20, "Hold button to");
    Heltec.display->drawString(0, 32, "send a ping!");
    Heltec.display->display();
  }
}

void displayStatus() {
  Heltec.display->clear();
  Heltec.display->drawString(0, 0, "Device ID: " + String(DEVICE_ID));
  Heltec.display->drawString(0, 12, "Battery: " + String(getBatteryVoltage(), 2) + "V");
  Heltec.display->drawString(0, 24, "GPS: " + (gps.location.isValid() ? "Locked" : "No Lock"));
  Heltec.display->display();
}

float getBatteryVoltage() {
  // Heltec V3 uses a voltage divider on GPIO 1
  // R1 = 100k, R2 = 100k
  // ADC range is 0-3.3V, but battery can be up to 4.2V
  // The ADC pin is connected to the middle of the divider
  // So, ADC voltage = Battery voltage * (R2 / (R1 + R2))
  // Battery voltage = ADC voltage * ((R1 + R2) / R2)
  // Battery voltage = ADC voltage * 2
  int adcValue = analogRead(1);
  float adcVoltage = (adcValue / 4095.0) * 3.3;
  return adcVoltage * 2;
}

// Button state machine
#define DEBOUNCE_DELAY 50
#define LONG_PRESS_DELAY 2000
#define DOUBLE_PRESS_GAP 250

int lastButtonState = HIGH;
int buttonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long pressTime = 0;
unsigned long releasedTime = 0;
bool buttonHeld = false;
int pressCount = 0;

void checkButton() {
    int reading = digitalRead(0);

    if (reading != lastButtonState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
        if (reading != buttonState) {
            buttonState = reading;
            if (buttonState == LOW) {
                // Button was just pressed
                pressTime = millis();
                buttonHeld = false;
                lastActivityTime = millis();
            } else {
                // Button was just released
                releasedTime = millis();
                if (!buttonHeld) {
                  pressCount++;
                }
            }
        }
    }

    lastButtonState = reading;

    // Handle long press
    if (buttonState == LOW && !buttonHeld && (millis() - pressTime) > LONG_PRESS_DELAY) {
        sendMessage("Quick Message!");
        buttonHeld = true; // Action taken, don't trigger short/double press
        pressCount = 0;    // Reset press count for safety
        lastActivityTime = millis();
    }

    // Handle double/short press after button is released and gap has passed
    if (pressCount > 0 && (millis() - releasedTime) > DOUBLE_PRESS_GAP) {
        if (pressCount == 1) {
            displayLastMessage();
        } else if (pressCount == 2) {
            displayStatus();
        }
        pressCount = 0; // Reset after action
        lastActivityTime = millis();
    }
}

void enterSleepMode() {
  // Put the ESP32 to sleep for 5 seconds to save power
  esp_sleep_enable_timer_wakeup(5000000); // 5 seconds
  esp_light_sleep_start();
}
