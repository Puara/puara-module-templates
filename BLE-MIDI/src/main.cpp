//****************************************************************************//
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
// Puara Module : BLE-MIDI template                                           //
//                                                                            //
// This template turns the board into a wireless MIDI controller. Computers,  //
// tablets, and phones find it with Bluetooth.                                //
//                                                                            //
// The board needs Bluetooth, which every ESP32 with WiFi has except the      //
// ESP32-S2. On this chip the sketch runs, and sends no MIDI message.         //
//                                                                            //
// In the Arduino IDE, install the library NimBLE-Arduino, and select a       //
// partition scheme with a large application (see the README).                //
//                                                                            //
// Puara Module Manager keeps the MIDI channel and the controller number in   //
// the settings of the device, and users change them on its web page.         //
//****************************************************************************//

#include "Arduino.h"
#include "puara.h"
#include "puara_bluetooth.h"
#include "puara_defaults.h"

#include <cmath>

Puara puara;

int midi_channel = 1;
int midi_controller = 1;

// Dummy sensor data used as example, between 0 and 10
float sensor;

/*
 * The onSettingsChanged() function is called when settings are saved in the web
 * interface (click on "Save" button). This allows user to change variables on
 * their board without needing to go through the code build/flash process again.
 */
void onSettingsChanged() {
  midi_channel = puara.getVarNumber("midiChannel");
  midi_controller = puara.getVarNumber("midiController");
}

/*
 * This function receives the MIDI messages of the computer, one at a time.
 */
void onMidiMessage(const PuaraAPI::MidiMessage& message) {
  switch (message.type) {
    case PuaraAPI::MIDI_NOTE_ON:
      printf("Note on: %d, velocity %d, channel %d\n", message.data1, message.data2, message.channel);
      break;
    case PuaraAPI::MIDI_NOTE_OFF:
      printf("Note off: %d, channel %d\n", message.data1, message.channel);
      break;
    case PuaraAPI::MIDI_CONTROL_CHANGE:
      printf("Controller %d: %d, channel %d\n", message.data1, message.data2, message.channel);
      break;
    default:
      break;
  }
}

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

  puara.set_settings_changed_handler(onSettingsChanged);
  onSettingsChanged();

  puara.set_ble_midi_handler(onMidiMessage);
  puara.start_ble_midi();
}

void loop() {
  /*
   If using actual sensors, read their values here instead of the dummy data.
  */

  /* Example for reading an analog sensor connected to pin 7 */
  // int sensor_analog = analogRead(7);

  // Update the dummy sensor variable with a slow wave
  sensor = 5 + 5 * std::sin(millis() / 1000.0f);

  // A MIDI controller has a value between 0 and 127. Send it only when it changes.
  static int last_value = -1;
  const int value = std::lround(sensor * 12.7f);
  if (value != last_value) {
    puara.send_ble_midi(PuaraAPI::MIDI_CONTROL_CHANGE, midi_channel, midi_controller, value);
    last_value = value;
  }

  /* Example for a note with the velocity 100, then its end:                  */
  // puara.send_ble_midi(PuaraAPI::MIDI_NOTE_ON, midi_channel, 60, 100);
  // puara.send_ble_midi(PuaraAPI::MIDI_NOTE_OFF, midi_channel, 60);

  /* For faster/slower transmission, manage speed of process here.            */
  vTaskDelay(10 / portTICK_PERIOD_MS);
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
