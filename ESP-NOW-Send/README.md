# ESP-NOW-Send

This template sends sensor data as OSC messages with ESP-NOW (the connectionless protocol of Espressif). ESP-NOW needs no router and no WiFi network, so it suits instruments and places where we do not control the network.

A computer cannot receive ESP-NOW packets. A second ESP32 board with the [ESP-NOW-Receive](../ESP-NOW-Receive/) template stays connected to the computer and forwards the messages.

## Quick Start

1. Upload `ESP-NOW-Receive` to the board that stays connected to the computer.
2. Upload this template to the board with the sensors.
3. Follow the README of `ESP-NOW-Receive` to read the messages on the computer. The address of the messages is `/Puara_001/sensor`.

To use several instruments, give another `id` to each of them in `src/puara_defaults.h`.

## Settings

The WiFi of the device stays off, so it has no web page. A computer changes the settings with OSC messages on the serial port (see [Control over USB](https://puara.github.io/puara-module/usb_control.html)).

| Setting | Default | Value |
|---------|---------|-------|
| `receiver` | empty | Address of the receiver, or empty to send to every board |
| `channel` | 6 | Channel of the radio (1 to 13), the same on every board |

With an empty `receiver`, no board confirms the messages, and a lost message stays lost. With an address, the radio repeats a lost message, and the device prints when the receiver does not answer. The receiver prints its address when it starts. The following messages save this address and restart the device:

```
/Puara_001/settings/receiver "24:0a:c4:00:00:01"
/Puara_001/writesettings
/Puara_001/reboot
```

## Security

ESP-NOW packets are not encrypted. Any ESP32 on the same channel can read them.
