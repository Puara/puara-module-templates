# Puara Module Templates for PlatformIO

---

**Société des Arts Technologiques (SAT)**
**Input Devices and Music Interaction Laboratory (IDMIL)**

---

This repository contains several platformIO templates to be used as a base to create devices that can be controlled over the network.

---

## Overview

Puara Module facilitates embedded system development by providing a set of pre-defined modules that manage the configuration, the web server, and the network connections so users can focus on prototyping the rest of their system.

### Why Use This?

This project is designed for artists and creators interested in:
- Developing distributed systems
- Creating interactive installations
- Building network-based projects
- Innovating digital instruments
- Designing new forms of creative interfaces

---

## How to Use Puara Module Templates with PlatformIO

1. **Install VSCode and PlatformIO**: Use [Visual Studio Code](https://code.visualstudio.com/) as code editor with the [PlatformIO](https://platformio.org/install/ide?install=vscode) IDE extension.

2. **Clone the `puara-module-templates` repository locally**: `git clone https://github.com/Puara/puara-module-templates.git`

3. **Open a puara template in VS Code**: Open VS Code, and select the platformIO extension on the left side. This will open the `PLATFORMIO` panel. From there select "Pick a folder", and navigate to one of the `puara-module-templates` subfolders, e.g., `puara-module-templates/basic/` (see below for a list of available templates). Click the "Select Folder" button. Wait for a bit while PlatformIO configures your project.
<p align="center">
  <img width="450" src="https://github.com/user-attachments/assets/1d87273a-c3e3-4d5b-890f-6fca498f09b5">
</p>

4. **Configure the board**: Ensure the `board` variable in the `platformio.ini` file matches your board's name. If needed you can find valid board IDs in [Boards](https://docs.platformio.org/en/latest/boards/index.html#boards) catalog, [Boards Explorer](https://registry.platformio.org/search?t=platform) or by using the [pio boards](https://docs.platformio.org/en/latest/core/userguide/cmd_boards.html#cmd-boards) terminal command.

5. **Edit the template**: You are now ready to edit the template according to your board/needs.

6. **Build and upload the firmware**: Once ready, you can use PlatformIO to build and upload the firmware to your board (`Build`/`Upload` under the `General` icon of the `PLATFORMIO` Project Tasks, which open with the extension button on the left). The web pages and the defaults are part of the firmware, so the project has no filesystem to upload.
<p align="center">
  <img width="150" src="https://github.com/user-attachments/assets/d0254aa6-c1f2-400f-97c6-873a5597637b">
</p>



> #### ⚠️ **Important detail for users**
> The firmware contains the web pages and the default configuration and settings of the device (`src/puara_defaults.h`). The values saved from the web pages or the serial port stay on the device after a firmware upload, and they take precedence over the defaults. To return a device to its defaults, send `/*/factoryreset` in the serial monitor (see [Control over USB](https://puara.github.io/puara-module/usb_control.html)).



---

## How It Works


**Every template related to Puara Module has a different set of options but they all generally respect the following explanation.**
The following sections are detailed more thoroughly in the [Puara Module](https://github.com/Puara/puara-module) doumentation.

### 1. Establishing WiFi

When initiating the program, the module manager will try to connect to the WiFi Network (SSID) defined in the configuration.
The `puara-module` supports three modes of operation:

1. **Station - Access Point (STA-AP) Mode** (Default):
   - The device connects to an existing WiFi network (station).
   - The device creates its own WiFi network (access point).
   - User has two ways to communicate with the board.

2. **Access Point (AP) Mode**:
   - The device does not connect to an existing WiFi network.
   - The device creates its own WiFi network (access point).

3. **Station (STA) Mode**:
   - The device connects to an existing WiFi network.
   - The Access Point is turned off with `persistent_AP=0`
   - Useful to limit Wifi pollution and securing device.


### 2. Making the Web Server Accessible

Browser-accessible pages available for configuring, scanning, and managing settings on your device are made availabe through Puara Module.

Once the web server is running, you can access it in two ways:

1. **Via IP Address**: Navigate to the device's IP address in your web browser (e.g., `http://192.168.4.1` for AP mode, or the assigned IP in STA/STA-AP modes which can be retrieved using `puara.staIP()`).

2. **Via mDNS Hostname**: If mDNS is enabled, you can access the device using its hostname (e.g., `http://your-device-name.local`). The default configuration enables mDNS with the name Puara_001, and the browser reaches the device at `puara_001.local`.

Using the web browser, users can modify variables that keep their value after reboot/shutdown of device without needing to rebuild/upload their program.
Access these values in the program by using:

```cpp
// For text fields
std::string my_string = puara.getVarText("variable_name");

// For number fields (all numbers are `doubles` -- see JSON documentation for explanation)
double my_number = puara.getVarNumber("variable_name");
```

#### Making of Custom Variables

The default settings of a template (`puara_default_settings` in `src/puara_defaults.h`) are an array of name-value pairs:

```json
{
    "settings": [
        {
            "name": "user_defined_text",
            "value": "user defined value"
        },
        {
            "name": "variable3",
            "value": 12.345
        }
    ]
}
```
Add or modify fields in this array, then build and upload the firmware. A device that already saved a setting keeps its saved value until a factory reset (see [Configuration and Settings](https://puara.github.io/puara-module/storage.html)).

---

For more detailed documentation, please refer to the mdBook in the puara-module's github repository.

---


## Available Templates

The [puara-module-templates](https://github.com/Puara/puara-module-templates) repository includes multiple examples demonstrating different use cases and functionalities.
Each example keeps its default configuration and settings in `src/puara_defaults.h`, and its partition table in `partitions.csv`. The web pages are part of the firmware.

The partition table has two partitions of 2.03 MB for the firmware (the `filesystem` template has only one). The second one is for updates over the network, which puara-module does not offer yet. A device with an older table gets the new one with the next upload over USB, and keeps its saved values (see [Firmware Size](https://puara.github.io/puara-module/firmware_size.html)).

---

### 1. Basic Example

A minimal example demonstrating core Puara Module functionality. This template:
- Initializes the Puara module manager
- Reads custom settings from the JSON configuration files
- Outputs dummy sensor data to the serial monitor
- Demonstrates how to access custom configuration variables using `getVarText()` and `getVarNumber()`

This is the best starting point for learning how to use the Puara framework.

---

### 2. OSC-Send Example

Demonstrates how to set up a basic OSC transmitter. This template:
- Sends dummy sensor data as OSC messages to a specified IP address and port
- Configurable OSC IP/port via the web interface without rebuilding/reflashing
- Shows how to use the `onSettingsChanged()` callback to update parameters dynamically
- Includes example code for reading analog sensors and digital signals

**Note**: Please refer to [CNMAT's OSC repository](https://github.com/CNMAT/OSC) on GitHub for more details on OSC.

---

### 3. OSC-Receive Example

Demonstrates how to receive and process OSC messages. This template:
- Listens for incoming OSC messages on a configurable UDP port
- Parses OSC messages and extracts data from them
- Demonstrates example processing of float values to control device outputs (e.g., LED brightness)
- Shows how to use the `onSettingsChanged()` callback for dynamic configuration

The example expects a float between [0,1] on the OSC address `/led/brightness` with the format: `/led/brightness f 0.34`

**Note**: Please refer to [CNMAT's OSC repository](https://github.com/CNMAT/OSC) on GitHub for more details on OSC.

---

### 4. OSC-Duplex Example

Combines both OSC-Send and OSC-Receive functionality in a single sketch. This template:
- Sends dummy sensor data to a remote OSC address
- Simultaneously receives OSC messages from remote sources
- Demonstrates full duplex OSC communication patterns
- Useful for bidirectional device communication scenarios

**Note**: Please refer to [CNMAT's OSC repository](https://github.com/CNMAT/OSC) on GitHub for more details on OSC.

---

### 5. BLE Advertising Example

Demonstrates connectionless data transmission via BLE advertising. This template:
- Uses BLE advertising to broadcast device information
- Encodes sensor data as CBOR payloads in BLE manufacturer data packets
- Broadcasts at configurable frequency (default 50Hz)
- Works seamlessly with the included ble-cbor-to-osc.py script to receive the data and convert it to osc messages

For detailed setup instructions and configuration options, refer to the template's README file.

---

### 6. Basic Gestures Example

Extends the basic template with gesture recognition (Puara-Gestures) capabilities using a pseudo-IMU (Inertial Measurement Unit). This template:
- Demonstrates how to read and process IMU sensor data
- Includes gesture detection logic
- Shows integration with the Puara module system

---

### 7. Button OSC Example

Demonstrates how to use button inputs with puara gestures and OSC messaging. This template:
- Reads digital button inputs (simulated button in template cas be replaced a real button)
- Shows event-driven communication patterns
- Evaluates the user interaction with button to determine if button is being held, pressed once, twice, or three times in a row, and such...
- Sends button state changes as OSC messages

---

### 8. Libmapper OSC Example

Demonstrates integration with libmapper, a distributed signal mapping system. This template:
- Uses libmapper to register signals that can be mapped remotely
- Combines libmapper with OSC messaging capabilities
- Shows how to use the Puara framework with advanced mapping scenarios

---

### 9. Filesystem Example

Keeps files on the device with LittleFS. This template:
- Reads a sequence of values from a text file of the `data/` folder, and prints one value per second
- Chooses the file with a setting of the web interface, without a new upload
- Writes a file on the device (the number of times the device started)

puara-module does not need a filesystem. Use this template only when your project has its own files, and upload them after the firmware. For detailed instructions, refer to the template's README file.

---

### 10. USB-MIDI Example

Turns an ESP32-S3 board into a MIDI controller on its USB cable, without a driver. This template:
- Sends dummy sensor data as MIDI control changes
- Receives MIDI messages and prints them on a serial port of the same USB cable
- Chooses the MIDI channel and the controller number with the settings of the web interface

For detailed instructions, refer to the template's README file.

---

### 11. ESP-NOW Examples

Send OSC messages between ESP32 boards without a router and without a WiFi network. These two templates work together:
- `ESP-NOW-Send` sends dummy sensor data as OSC messages with ESP-NOW, and keeps the WiFi off
- `ESP-NOW-Receive` is the relay. It stays connected to a computer with a USB cable, and forwards the messages to its serial port. It can also send its own sensor data on the cable, without any radio.
- The included serial-to-osc.py script forwards the messages to a UDP port, for programs that cannot read OSC from a serial port

For detailed instructions, refer to their README files.

---

### 11. Bluetooth Examples

Use a device without a cable and without a network. The two templates need a board with Bluetooth (every ESP32 with WiFi except the ESP32-S2):
- `BLE-MIDI` turns the board into a wireless MIDI controller for computers, tablets, and phones
- `BLE-Serial` sends OSC messages to a computer, and receives the same control messages as the USB port
- The included bluetooth-to-osc.py script forwards the OSC messages between the device and UDP ports

The template `ble-advertising` also uses Bluetooth. It broadcasts sensor data to every computer around, without a connection.

These templates need the version of puara-module that comes after 2.0.0. For detailed instructions, refer to their README files.

---


## References

Learn more about the research related to Puara:

- [Puara GitHub Repository](https://github.com/Puara)
- [SAT](http://www.sat.qc.ca) // [SAT-R&D](https://sat.qc.ca/fr/recherche/)
- [IDMIL](http://www.idmil.org)

---

## Licensing

The code in this project is licensed under the MIT license, unless otherwise specified within the file.
