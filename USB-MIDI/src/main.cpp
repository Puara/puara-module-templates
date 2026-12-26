//****************************************************************************//
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
// Puara Module : USB-MIDI template                                           //
//                                                                            //
// This template turns the board into a MIDI controller. A computer, a        //
// tablet, or a phone sees it on the USB cable without a driver.              //
//                                                                            //
// The board needs a USB port that the sketch controls (USB-OTG). Use an      //
// ESP32-S3, because the original ESP32, the C3, and the C6 have no such port.//
//                                                                            //
// In the Arduino IDE, select these options in the menu Tools:                //
//   USB Mode: USB-OTG (TinyUSB)                                              //
//   USB CDC On Boot: Disabled                                                //
//                                                                            //
// Puara Module Manager keeps the MIDI channel and the controller number in   //
// the settings of the device, and users change them on its web page.         //
//****************************************************************************//

#include "Arduino.h"

#if !CONFIG_TINYUSB_MIDI_ENABLED
#error "This template needs a board with USB-OTG, for example an ESP32-S3"
#endif
#if ARDUINO_USB_CDC_ON_BOOT && !ARDUINO_USB_MODE
#error "Disable the option USB CDC On Boot, because the USB must start after the MIDI device"
#endif

#include "USB.h"
#include "USBMIDI.h"
#include "puara.h"
#include "puara_defaults.h"

#include <cmath>

Puara puara;

// Created in setup(), when the name of the device is known
USBMIDI* midi = nullptr;

// Serial port on the same USB cable. Serial is the port on the RX and TX pins of the board.
USBCDC usb_serial;

uint8_t midi_channel = 1;
uint8_t midi_controller = 1;

// Dummy sensor data used as example, between 0 and 10
float sensor;

/*
 * The onSettingsChanged() function is called when settings are saved in the web
 * interface (click on "Save" button). This allows user to change variables on
 * their board without needing to go through the code build/flash process again.
 */
void onSettingsChanged() {
  midi_channel = static_cast<uint8_t>(puara.getVarNumber("midiChannel"));
  midi_controller = static_cast<uint8_t>(puara.getVarNumber("midiController"));
}

void setup() {
  Serial.begin(115200);

  // Default configuration and settings of this device (see puara_defaults.h)
  puara.set_default_config_json(puara_default_config);
  puara.set_default_settings_json(puara_default_settings);

  /*
   * The USB starts before puara.start(), which takes several seconds to connect
   * to the WiFi. The MIDI software shows the name of the device (Puara_001).
   */
  puara.read_config_json();
  midi = new USBMIDI(puara.dmi_name().c_str());
  usb_serial.begin();
  USB.productName(puara.dmi_name().c_str());
  USB.begin();

  puara.start();
  puara.set_settings_changed_handler(onSettingsChanged);
  onSettingsChanged();
}

/*
 * This function receives the MIDI messages. The first byte holds the type of the
 * message and its channel, and the two others hold its data.
 */
void onMidiMessage(const midiEventPacket_t& message) {
  const uint8_t type = message.byte1 & 0xF0;
  const uint8_t channel = (message.byte1 & 0x0F) + 1;
  if (type == 0x90 && message.byte3 > 0) {
    usb_serial.printf("Note on: %d, velocity %d, channel %d\n", message.byte2, message.byte3, channel);
  } else if (type == 0x80 || type == 0x90) {
    usb_serial.printf("Note off: %d, channel %d\n", message.byte2, channel);
  } else if (type == 0xB0) {
    usb_serial.printf("Controller %d: %d, channel %d\n", message.byte2, message.byte3, channel);
  }
}

void loop() {
  midiEventPacket_t message;
  while (midi->readPacket(&message)) {
    onMidiMessage(message);
  }

  /*
   If using actual sensors, read their values here instead of the dummy data.
  */

  /* Example for reading an analog sensor connected to pin 7 */
  // int sensor_analog = analogRead(7);

  // Update the dummy sensor variable with a slow wave
  sensor = 5 + 5 * std::sin(millis() / 1000.0f);

  // A MIDI controller has a value between 0 and 127. Send it only when it changes.
  static int last_value = -1;
  const int value = constrain(std::lround(sensor * 12.7f), 0L, 127L);
  if (value != last_value) {
    midi->controlChange(midi_controller, value, midi_channel);
    last_value = value;
  }

  /* Other messages: noteOn(note, velocity, channel), noteOff(note, velocity, */
  /* channel), pitchBend(value, channel), programChange(program, channel).    */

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
