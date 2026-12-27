# Puara Module : Filesystem Example

## Overview

This template keeps files on the device with LittleFS (a filesystem for flash memory). puara-module does not need a filesystem, because the web pages are part of the firmware and the configuration and the settings stay in NVS. Use this template when your project has its own files, for example sequences, calibration tables, or logs.

This template:
- Reads a sequence of values from a text file of the `data/` folder, and prints one value per second in the serial monitor
- Chooses the file with the `sequence_file` setting (`/wave.txt` or `/ramp.txt`), which you can change on the settings page without a new upload
- Counts the starts of the device in `/starts.txt`, a file that the device writes

## Uploading the Files

The firmware and the files are two separate uploads. Upload the firmware first, then the files.

- **PlatformIO**: Click `Upload Filesystem Image` under the `Platform` icon of the `PLATFORMIO` Project Tasks, or run `pio run -t uploadfs`.
- **Arduino IDE**: Install the [arduino-littlefs-upload](https://github.com/earlephilhower/arduino-littlefs-upload) extension and close the serial monitor. Then press `[Ctrl]` + `[Shift]` + `[P]` (`[⌘]` + `[Shift]` + `[P]` on macOS) and choose `Upload LittleFS to Pico/ESP8266/ESP32`.

An upload of the files replaces the whole filesystem, so it also erases the files that the device wrote (`/starts.txt` in this template). It does not change the configuration and the settings saved on the device.

Without this upload, the sketch formats an empty filesystem, prints `Could not open /wave.txt. Did you upload the filesystem?`, and the rest of the device works as usual.

## Partition Table

The `partitions.csv` file of this template gives 1 MB to the files (the `littlefs` partition) and about 2.9 MB to the firmware. The other templates have no `littlefs` partition, and have two partitions of 1.9 MB for the firmware. The second one is for updates over the network, which this template cannot receive. The `puara` partition stays at the same address, so a device that already runs one of our templates keeps its configuration and its settings.

To change the space of the files, edit the size of `app0` and the offset and size of `littlefs`. The offset of an `app` partition must be a multiple of 0x10000, and the partitions must not overlap.

`LittleFS.begin()` receives the name of the partition. Without it, the library looks for a partition named `spiffs`.

## Using the Files in Your Code

```cpp
#include <LittleFS.h>

LittleFS.begin(true, "/littlefs", 10, "littlefs");

File file = LittleFS.open("/wave.txt", "r");
```

The paths start at the root of the `data/` folder (`data/wave.txt` becomes `/wave.txt`). The [LittleFS examples of the Arduino core](https://github.com/espressif/arduino-esp32/tree/master/libraries/LittleFS) show the other functions.

The web pages, the WiFi, and the settings work as in the `basic` template (see its README).
