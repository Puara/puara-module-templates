//****************************************************************************//
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
// Puara Module : BLE-Serial template                                         //
//                                                                            //
// This template opens a serial port over Bluetooth. A computer receives the  //
// sensor data as OSC messages, and controls the device with the same OSC     //
// messages as on the USB cable (see Control over USB in the book).           //
//                                                                            //
// The board needs Bluetooth, which every ESP32 with WiFi has except the      //
// ESP32-S2. On this chip the sketch uses only the USB cable.                 //
//                                                                            //
// In the Arduino IDE, install the library NimBLE-Arduino, and select a       //
// partition scheme with a large application (see the README).                //
//****************************************************************************//

#include "Arduino.h"
#include "puara.h"
#include "puara_bluetooth.h"
#include "puara_defaults.h"
#include <OSCMessage.h>

#include <vector>

Puara puara;

// Dummy sensor data used as example
float sensor;

// CNMAT's OSC library writes the bytes of a message to a Print object. This one keeps them.
class Packet : public Print {
public:
  size_t write(uint8_t byte) override {
    bytes.push_back(byte);
    return 1;
  }
  std::vector<uint8_t> bytes;
};

void setup() {
#ifdef Arduino_h
  Serial.begin(115200);
#endif
  // Default configuration and settings of this device (see puara_defaults.h)
  puara.set_default_config_json(puara_default_config);
  puara.set_default_settings_json(puara_default_settings);

  // The setting "wifi" chooses the radios, so the same firmware works with and without WiFi
  puara.read_settings_json();
  puara.use_wifi(puara.getVarNumber("wifi") != 0);
  puara.start();

  puara.start_ble_serial(puara.getVarNumber("passkey"));
}

void loop() {
  /*
   If using actual sensors, read their values here instead of the dummy data.
  */

  /* Example for reading an analog sensor connected to pin 7 */
  // int sensor_analog = analogRead(7);

  // Update the dummy sensor variable with a random number
  sensor = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 10));

  /* puara.dmi_name() uses the "device" and "id" fields of the configuration. */
  /* The default OSC address is "/Puara_001/sensor".                          */
  OSCMessage message(("/" + puara.dmi_name() + "/sensor").c_str());
  message.add(sensor);

  /* send_serial_osc() sends the message on the USB cable, and on Bluetooth   */
  /* when a computer is connected.                                            */
  Packet packet;
  message.send(packet);
  puara.send_serial_osc(packet.bytes.data(), packet.bytes.size());

  /* For faster/slower transmission, manage speed of process here.            */
  vTaskDelay(20 / portTICK_PERIOD_MS);
}

/*
 * The Arduino header defines app_main and conflicts with having an app_main
 * function in code. This ifndef makes the code valid in case we remove the
 * Arduino header in the future.
 */
#ifndef Arduino_h
extern "C" {
void app_main(void);
}

void app_main() {
  setup();
  while (1) {
    loop();
  }
}
#endif
