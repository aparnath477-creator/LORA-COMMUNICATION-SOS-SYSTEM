/*
  RESCUE LoRa - RECEIVER (starter firmware)
  Board: ESP32 DevKit V1
  Assumed display: 128x64 SSD1306 I2C OLED at address 0x3C
  Assumed libraries:
    - LoRa by Sandeep Mistry
    - Adafruit GFX Library
    - Adafruit SSD1306

  IMPORTANT:
  The report gives the receiver LoRa pin reference below. Verify it against
  your physical wiring. Confirm the OLED controller before using SSD1306 code.
*/

#include <SPI.h>
#include <LoRa.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Receiver pin reference from the project report
#define LORA_SCK    18
#define LORA_MISO   19
#define LORA_MOSI   23
#define LORA_SS      5
#define LORA_RST    14
#define LORA_DIO0   26

#define OLED_SDA    21
#define OLED_SCL    22
#define OLED_ADDR  0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Must match the sender and the exact module's supported/legal frequency.
#define LORA_FREQUENCY 433E6

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void showMessage(const String &line1, const String &line2 = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(line1);
  if (line2.length()) display.println(line2);
  display.display();
}

void showPacket(const String &packet) {
  // Expected format: RESCUE,SOS,latitude,longitude,senderMillis
  String fields[5];
  int start = 0;

  for (int i = 0; i < 5; i++) {
    int comma = packet.indexOf(',', start);
    if (comma == -1) {
      fields[i] = packet.substring(start);
      break;
    }
    fields[i] = packet.substring(start, comma);
    start = comma + 1;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("!!! SOS ALERT !!!");

  if (fields[0] == "RESCUE" && fields[1] == "SOS") {
    display.println("Emergency message");
    if (fields[2] == "NO_FIX") {
      display.println("GPS: No valid fix");
    } else {
      display.print("Lat: ");
      display.println(fields[2]);
      display.print("Lon: ");
      display.println(fields[3]);
    }
    display.print("RSSI: ");
    display.print(LoRa.packetRssi());
    display.println(" dBm");
  } else {
    display.println("Unrecognised packet:");
    display.println(packet.substring(0, 35));
  }

  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("ERROR: OLED not found. Check controller/address/wiring.");
    while (true) delay(1000);
  }

  showMessage("RESCUE LoRa", "Starting receiver...");

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_FREQUENCY)) {
    Serial.println("ERROR: LoRa initialisation failed. Check wiring/frequency.");
    showMessage("LoRa init failed", "Check module/wiring");
    while (true) delay(1000);
  }

  showMessage("RESCUE LoRa", "Waiting for SOS...");
  Serial.println("RESCUE LoRa receiver ready.");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }

    Serial.print("RX: ");
    Serial.println(incoming);
    Serial.print("RSSI: ");
    Serial.println(LoRa.packetRssi());

    showPacket(incoming);
  }
}
