//****************************************************************************//
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
// Puara Module : ESP-NOW-Receive template                                    //
//                                                                            //
// This template is the relay between ESP-NOW and a computer. It receives the //
// OSC messages that other ESP32 boards send (see the template ESP-NOW-Send), //
// and forwards them on the USB cable. The computer reads OSC messages in     //
// SLIP frames, at 115200 baud.                                               //
//                                                                            //
// The board can also send its own sensor data on the cable. With the channel //
// 0 it does only this, and uses no radio.                                    //
//                                                                            //
// The WiFi stays off, so this device has no web page. Change its settings    //
// with OSC messages on the serial port (see the README of this template).    //
//****************************************************************************//

#include "Arduino.h"
#include "puara.h"
#include "puara_defaults.h"
#include <OSCMessage.h>

#include <vector>

Puara puara;

// Dummy sensor data of this board, used as example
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
 * This function receives the packets, one at a time. ESP-NOW packets are not
 * encrypted, and any board on the same channel can send one. send_serial_osc()
 * ignores the packets that are not OSC.
 */
void onPacket(const PuaraAPI::EspNowPacket& packet) {
  puara.send_serial_osc(packet.data, packet.size);

  /* packet.source is the address of the sender, and packet.rssi the strength */
  /* of the signal in dBm. To accept only one sender, compare its address:    */
  // if (packet.source == "24:0a:c4:00:00:01") { ... }
}

void setup() {
#ifdef Arduino_h
  Serial.begin(115200);
#endif
  // Default configuration and settings of this device (see puara_defaults.h)
  puara.set_default_config_json(puara_default_config);
  puara.set_default_settings_json(puara_default_settings);

  puara.use_wifi(false);
  puara.start();

  // The channel 0 keeps the radio off
  const int channel = puara.getVarNumber("channel");
  if (channel != 0) {
    puara.set_espnow_handler(onPacket);
    puara.start_espnow(channel);
  }
}

void loop() {
  // onPacket() runs in its own task, so this function only sends the data of this board
  if (puara.getVarNumber("own_sensor") != 0) {
    /*
     If using actual sensors, read their values here instead of the dummy data.
    */

    /* Example for reading an analog sensor connected to pin 7 */
    // int sensor_analog = analogRead(7);

    // Update the dummy sensor variable with a random number
    sensor = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 10));

    // The default OSC address is "/Receiver_001/sensor"
    OSCMessage message(("/" + puara.dmi_name() + "/sensor").c_str());
    message.add(sensor);

    Packet packet;
    message.send(packet);
    puara.send_serial_osc(packet.bytes.data(), packet.bytes.size());
  }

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
