/*
  RESCUE LoRa - SENDER (starter firmware)
  Board: ESP32 DevKit V1
  Assumed libraries:
    - LoRa by Sandeep Mistry
    - TinyGPSPlus by Mikal Hart

  IMPORTANT:
  1. Confirm the LoRa module frequency and set LORA_FREQUENCY accordingly.
  2. Confirm every GPIO against your actual wiring before powering the board.
  3. This is starter firmware, not a verified build of the team's hardware.
*/

#include <SPI.h>
#include <LoRa.h>
#include <TinyGPSPlus.h>

// ---------- USER-CONFIGURABLE PIN SETTINGS ----------
#define LORA_SCK    18
#define LORA_MISO   19
#define LORA_MOSI   23
#define LORA_SS      5
#define LORA_RST    14
#define LORA_DIO0   26

#define GPS_RX_PIN  16  // ESP32 RX <- GPS TX
#define GPS_TX_PIN  17  // ESP32 TX -> GPS RX (often not needed)
#define SOS_BUTTON  27  // button between GPIO27 and GND; INPUT_PULLUP

// Set this to the frequency supported by your exact LoRa module
// and permitted for your location. Sender and receiver MUST match.
#define LORA_FREQUENCY 433E6

#define SEND_COOLDOWN_MS 3000UL

HardwareSerial gpsSerial(1);
TinyGPSPlus gps;

unsigned long lastSendMs = 0;
bool previousButtonState = HIGH;

void readGPS() {
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }
}

void sendSOS() {
  const bool locationValid = gps.location.isValid() &&
                             gps.location.age() < 10000;

  String packet = "RESCUE,SOS,";
  if (locationValid) {
    packet += String(gps.location.lat(), 6);
    packet += ",";
    packet += String(gps.location.lng(), 6);
  } else {
    packet += "NO_FIX,NO_FIX";
  }

  packet += ",";
  packet += String(millis());

  LoRa.beginPacket();
  LoRa.print(packet);
  int result = LoRa.endPacket();

  Serial.print("TX: ");
  Serial.println(packet);
  Serial.println(result == 1 ? "LoRa packet sent." : "LoRa send failed.");
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(SOS_BUTTON, INPUT_PULLUP);
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  Serial.println("\nRESCUE LoRa Sender starting...");

  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("ERROR: LoRa initialisation failed. Check wiring/frequency.");
    while (true) delay(1000);
  }

  Serial.println("LoRa sender ready. Press SOS button to send an alert.");
}

void loop() {
  readGPS();

  bool buttonState = digitalRead(SOS_BUTTON);
  // Detect a new press (HIGH -> LOW), with a simple cooldown.
  if (previousButtonState == HIGH && buttonState == LOW &&
      millis() - lastSendMs >= SEND_COOLDOWN_MS) {
    delay(35); // basic contact debounce
    if (digitalRead(SOS_BUTTON) == LOW) {
      sendSOS();
      lastSendMs = millis();
    }
  }

  previousButtonState = buttonState;
}
