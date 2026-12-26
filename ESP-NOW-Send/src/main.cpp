//****************************************************************************//
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
// Puara Module : ESP-NOW-Send template                                       //
//                                                                            //
// This template sends sensor data as OSC messages with ESP-NOW, which needs  //
// no router and no WiFi network. A second ESP32 board with the template      //
// ESP-NOW-Receive forwards the messages to a computer.                       //
//                                                                            //
// The WiFi stays off, so this device has no web page. Change its settings    //
// with OSC messages on the serial port (see the README of this template).    //
//****************************************************************************//

#include "Arduino.h"
#include "puara.h"
#include "puara_defaults.h"
#include <OSCMessage.h>

#include <iostream>
#include <vector>

Puara puara;

// Address of the board that receives the messages, or an empty text for every board
std::string receiver;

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

/*
 * The onSettingsChanged() function is called when a computer saves the settings
 * with the message /writesettings. A new channel needs a restart of the device.
 */
void onSettingsChanged() { receiver = puara.getVarText("receiver"); }

void setup() {
#ifdef Arduino_h
  Serial.begin(115200);
#endif
  // Default configuration and settings of this device (see puara_defaults.h)
  puara.set_default_config_json(puara_default_config);
  puara.set_default_settings_json(puara_default_settings);

  puara.use_wifi(false);
  puara.start();
  puara.start_espnow(puara.getVarNumber("channel"));

  puara.set_settings_changed_handler(onSettingsChanged);
  receiver = puara.getVarText("receiver");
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
  //  message.add(sensor_analog);

  /* A packet holds up to 250 bytes. To group several messages in one packet, */
  /* see OSCBundle in CNMAT's OSC repository.                                 */
  Packet packet;
  message.send(packet);

  /*
   * With the address of a receiver, send_espnow() returns true only when this
   * board received the packet. The function takes longer when the board is off.
   */
  const bool sent = puara.send_espnow(packet.bytes.data(), packet.bytes.size(), receiver);

  static bool last_sent = true;
  if (sent != last_sent) {
    std::cout << (sent ? "The receiver answers again" : "The receiver does not answer") << std::endl;
    last_sent = sent;
  }

  /* For faster/slower transmission, manage speed of process here.            */
  /* This task currently sends a message every 20 ms, plus the time of the    */
  /* radio (about 2 ms).                                                      */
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
