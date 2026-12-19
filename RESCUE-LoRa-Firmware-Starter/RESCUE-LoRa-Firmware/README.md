# RESCUE LoRa - Starter Firmware

This folder contains example sender and receiver sketches for the project's
proposed ESP32 + LoRa + GPS + OLED architecture.

## Files
- `Sender/sender.ino` - reads a GPS receiver and sends an SOS packet when the
  push button is pressed.
- `Receiver/receiver.ino` - receives LoRa packets and displays the alert and
  coordinates on an assumed SSD1306 OLED.

## Arduino IDE libraries
Install these libraries using Library Manager:
1. LoRa (Sandeep Mistry)
2. TinyGPSPlus (Mikal Hart)
3. Adafruit GFX Library
4. Adafruit SSD1306

Also install the ESP32 board support package and select the correct ESP32 board.

## Pin assumptions
### Receiver
The project report lists this receiver reference:
- LoRa SCK GPIO18, MISO GPIO19, MOSI GPIO23
- LoRa NSS/CS GPIO5, RESET GPIO14, DIO0 GPIO26
- OLED SDA GPIO21, SCL GPIO22, planned I2C address 0x3C

### Sender (example only; confirm your wiring)
- LoRa pins use the same example mapping as receiver.
- GPS TX -> ESP32 GPIO16 (ESP32 RX)
- GPS RX -> ESP32 GPIO17 (ESP32 TX; may be unused)
- SOS push button between GPIO27 and GND, using `INPUT_PULLUP`

## Before uploading
- Confirm exact LoRa module model, frequency, antenna and local radio rules.
- Set the same `LORA_FREQUENCY` in both sketches. The value in the code is
  only an example and may not match your module or permitted band.
- Confirm whether your OLED is SSD1306. If it is SH1106, use a compatible
  SH1106 library and adapt the display code.
- Check the GPS module's baud rate and voltage requirements.
- Verify wiring with power disconnected. SX127x radio modules are 3.3V devices;
  use a suitable regulated supply and compatible logic levels.
- Attach the correct antenna before transmitting.
- Test with both units close together first, in a controlled, permitted setting.

## Important project-status note
These sketches are starter code based on the report's proposed architecture.
They have not been verified against your actual hardware. Do not describe the
system as successfully tested, or claim a communication range, until you have
compiled, uploaded and recorded real test results. LoRa SOS should not be
treated as a guaranteed emergency service.
