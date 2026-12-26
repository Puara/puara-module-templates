# USB-MIDI

This template turns the board into a MIDI controller on its USB cable. A computer, a tablet, or a phone uses it without a driver and without a network. The board sends a dummy sensor value as MIDI control changes, and prints the MIDI messages that it receives.

## Board

The template needs an ESP32-S3 board (for example, the Seeed Studio XIAO ESP32-S3), because the sketch must control the USB port. The original ESP32 (TinyPICO, M5StickC), the ESP32-C3, and the ESP32-C6 cannot do it. On a board with two USB connectors, use the one that is connected to the ESP32-S3 (its label is often **USB** or **OTG**).

## Build

`platformio.ini` already selects the USB options. In the Arduino IDE, select these options in the menu **Tools**:

- **USB Mode**: USB-OTG (TinyUSB)
- **USB CDC On Boot**: Disabled

If the computer cannot upload a new firmware, hold the button **BOOT** of the board, connect the USB cable, release the button, and upload again.

## Settings

Change the settings on the web page of the device (see [Browser Pages](https://puara.github.io/puara-module/browser.html)). They apply when you save them.

| Setting | Default | Value |
|---------|---------|-------|
| `midiChannel` | 1 | MIDI channel, from 1 to 16 |
| `midiController` | 1 | Number of the controller, from 0 to 127 (1 is the modulation wheel) |

The MIDI software shows the name of the device (`Puara_001`). To use several devices, give another `id` to each of them in `src/puara_defaults.h`. puara-module 2.0.0 uses the `id` of this file for the USB name, and later versions also use the one saved on the web page.

## Serial Port

The same USB cable carries a serial port, which shows the text that the sketch prints with `usb_serial`. The messages of [Control over USB](https://puara.github.io/puara-module/usb_control.html) use the RX and TX pins of the board (`Serial`), because the sketch uses the USB port for MIDI.
