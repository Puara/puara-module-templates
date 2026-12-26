//****************************************************************************//
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
// Puara Module : ESP-NOW-Receive template                                    //
//                                                                            //
// This template receives the OSC messages that other ESP32 boards send with  //
// ESP-NOW (see the template ESP-NOW-Send), and forwards them to a computer   //
// on the USB cable. The computer reads OSC messages in SLIP frames, at       //
// 115200 baud.                                                               //
//                                                                            //
// The WiFi stays off, so this device has no web page. Change its settings    //
// with OSC messages on the serial port (see the README of this template).    //
//****************************************************************************//

#include "Arduino.h"
#include "puara.h"
#include "puara_defaults.h"

Puara puara;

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

  puara.set_espnow_handler(onPacket);
  puara.start_espnow(puara.getVarNumber("channel"));
}

void loop() {
  // onPacket() runs in its own task, so this function has nothing to do
  vTaskDelay(1000 / portTICK_PERIOD_MS);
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
