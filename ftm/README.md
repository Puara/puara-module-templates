# Puara Module : FTM Example

## Overview

Measures the distance between a board (the initiator) and up to four access points (the responders) with Fine Time Measurement (FTM, the distance measurement of the WiFi standard). This template:
- Finds the responders by their network names, which are settings of the device
- Takes 1000 measurements per responder at one position, and prints them as CSV on the serial port
- Prints the number of successes and errors per responder at the end

The original ESP32 (the TinyPICO, for example) does not support FTM. The template uses an ESP32-C3 by default.

**Note**: the FTM functions are not in a release of `puara-module` yet. The template needs a local clone of `puara-module` next to `puara-module-templates`, with the functions of [pull request 102](https://github.com/Puara/puara-module/pull/102) on top of release 2.0.0.

## How to Run a Test

1. Turn on the responders. By default, their network names are `ftm_responder_001` to `ftm_responder_004`.
2. Set `CURRENT_POSITION` in `src/main.cpp` to the position of the initiator, then build and upload the firmware.
3. Open the serial monitor at 115200 baud and save the output. The lines that start with `#` are comments, and the other lines are CSV.
4. Repeat steps 2 and 3 for each position.

The coordinates of the positions and of the responders for the CSV output are in `src/main.cpp` (`test_positions` and `responder_info`).

## Configuration and Settings

The default configuration and settings of the device are in `src/puara_defaults.h`. The program reads the network names of the responders (`Responder1_SSID` to `Responder4_SSID`) from the settings.

You can also change the settings from the web pages of the device. Connect to its access point (`ftm_initiator_001` by default) and open `ftm_initiator_001.local` or the IP address of the board in a browser. The saved values stay on the device after a firmware upload, and they take precedence over the defaults of `src/puara_defaults.h`. To return to the defaults, send `/*/factoryreset` in the serial monitor.
