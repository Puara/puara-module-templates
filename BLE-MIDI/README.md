# BLE-MIDI

This template turns the board into a wireless MIDI controller with Bluetooth. The board sends a dummy sensor value as MIDI control changes, and prints the MIDI messages that it receives.

## Board

The template works on every ESP32 board with Bluetooth (ESP32, ESP32-S3, ESP32-C3, and ESP32-C6). The ESP32-S2 has no Bluetooth. The sketch still builds and runs on this chip, prints this fact, and sends no MIDI message.

## Build

`platformio.ini` already contains the library NimBLE-Arduino. In the Arduino IDE:

1. Install **NimBLE-Arduino** by h2zero in the Library Manager.
2. Select **Tools/Partition Scheme/Minimal SPIFFS**, because the default scheme of many boards is too small.

## Connect

The name of the device is `Puara_001`. To use several devices, give another `id` to each of them in `src/puara_defaults.h`.

- **macOS**: Open **Audio MIDI Setup**, then the **MIDI Studio** window. Select the Bluetooth button, and connect the device.
- **iPhone and iPad**: Connect the device in the Bluetooth MIDI menu of the music app.
- **Linux**: Run `bluetoothctl`, then `scan le`, then `connect` with the address of the device. `aconnect -l` lists the new MIDI port.
- **Windows**: The support depends on the version of Windows and on the music software.

We tested the template with Linux only. The page [Bluetooth](https://puara.github.io/puara-module/bluetooth.html) of the book has more details.

## Settings

Change the settings on the web page of the device (see [Browser Pages](https://puara.github.io/puara-module/browser.html)), or with OSC messages on the USB cable (see [Control over USB](https://puara.github.io/puara-module/usb_control.html)).

| Setting | Default | Value |
|---------|---------|-------|
| `midiChannel` | 1 | MIDI channel, from 1 to 16 |
| `midiController` | 1 | Number of the controller, from 0 to 127 (1 is the modulation wheel) |
| `wifi` | 1 | 1 starts the WiFi and the web page, 0 uses only Bluetooth |

The MIDI settings apply when you save them, and `wifi` applies after a restart.

With the WiFi off, the rhythm of the messages is more regular, and the device has no web page. The following messages on the USB cable turn the WiFi on again:

```
/Puara_001/settings/wifi 1
/Puara_001/writesettings
/Puara_001/reboot
```

## Security

The MIDI port has no password. Any device nearby can connect to it, receive its messages, and send others.
