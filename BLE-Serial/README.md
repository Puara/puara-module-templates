# BLE-Serial

This template opens a serial port over Bluetooth. A computer receives the sensor data as OSC messages without a cable and without a network, and controls the device with the same messages as on the USB cable (see [Control over USB](https://puara.github.io/puara-module/usb_control.html)).

## Board

The template works on every ESP32 board with Bluetooth (ESP32, ESP32-S3, ESP32-C3, and ESP32-C6). The ESP32-S2 has no Bluetooth. The sketch still builds and runs on this chip, and sends its data only on the USB cable.

## Build

`platformio.ini` already contains the libraries. In the Arduino IDE:

1. Install **NimBLE-Arduino** by h2zero and **OSC** by Adrian Freed in the Library Manager.
2. Select **Tools/Partition Scheme/Minimal SPIFFS**, because the default scheme of many boards is too small.

## Passkey

The computer needs the passkey of the device (`123456` by default). The messages of this port can read and change the passwords of the device, so choose your own passkey before you use the device in public. Change the setting `passkey` on the web page, or in `src/puara_defaults.h`.

## Read the Messages on a Computer

The script `bluetooth-osc-script/bluetooth-to-osc.py` forwards the messages between the device and UDP ports, for Max, Pure Data, SuperCollider, or ossia score. It needs Python 3.10 or later:

```
cd bluetooth-osc-script
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
python bluetooth-to-osc.py
```

On Windows, create the environment with `py -m venv venv`, and activate it with `venv\Scripts\activate`.

- **Linux**: Give the passkey to the script, for example `python bluetooth-to-osc.py --passkey 123456`. The script pairs the computer again at each connection.
- **macOS**: The system asks for the passkey in a window at the first connection.
- **Windows**: Pair the device in the Bluetooth settings before you start the script. The system asks for the passkey.

We tested the script with Linux only.

The messages of the device (`/Puara_001/sensor`) arrive on the UDP port 9001 of the same computer. To control the device, send OSC messages to the UDP port 9002 of this computer, for example `/Puara_001/info`. The replies arrive on the port 9001.

| Argument | Default | Value |
|---------|---------|-------|
| `--name` | `Puara_001` | Name of the device |
| `--passkey` | none | Passkey of the device, on Linux |
| `--osc-address` | `127.0.0.1` | IP address that receives the messages of the device |
| `--osc-port` | `9001` | UDP port that receives the messages of the device |
| `--listen-port` | `9002` | UDP port of this computer for the messages to the device |

If a computer that already paired cannot connect, remove the device from its Bluetooth settings and pair it again.

## Settings

| Setting | Default | Value |
|---------|---------|-------|
| `passkey` | 123456 | Number from 0 to 999999 |
| `wifi` | 1 | 1 starts the WiFi and the web page, 0 uses only Bluetooth and USB |

Both settings apply after a restart. With the WiFi off, change them with the messages `/Puara_001/settings/wifi 1`, `/Puara_001/writesettings`, and `/Puara_001/reboot`, on the USB cable or over Bluetooth.
