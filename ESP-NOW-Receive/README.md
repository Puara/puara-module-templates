# ESP-NOW-Receive

This template is the relay between ESP-NOW and a computer. It receives the OSC messages that other ESP32 boards send, and forwards them to a computer on the USB cable. Use it with [ESP-NOW-Send](../ESP-NOW-Send/) on the other boards. One receiver serves several boards.

Boards that use ESP-NOW can also exchange data with each other without a computer. They need a relay only when a computer has to receive the data.

The relay can also send its own sensor data on the cable, with or without the radio (see [Sensors on this Board](#sensors-on-this-board)).

## Read the Messages on a Computer

The board sends each OSC message in a SLIP frame (the format of OSC 1.1 for serial ports), at 115200 baud. Close the serial monitor before you open the port with another program.

### Programs that read OSC from a serial port

In [ossia score](https://ossia.io/), add an **OSC** device, and select the protocol **Serial port**, the name of the port, 115200 baud, and the framing **SLIP**.

### Other programs

The script `serial-osc-script/serial-to-osc.py` forwards the messages to a UDP port, for the programs that receive OSC only from the network (Max, Pure Data, or SuperCollider, for example). It needs Python 3.8 or later:

```
cd serial-osc-script
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
python serial-to-osc.py
```

On Windows, create the environment with `py -m venv venv`, and activate it with `venv\Scripts\activate`.

The script sends the messages to the port 9001 of the same computer. Choose another destination with these arguments:

- `--osc-address`: IP address of the destination (default `127.0.0.1`)
- `--osc-port`: UDP port of the destination (default `9001`)
- `--port`: serial port of the board, for example `COM3` or `/dev/ttyACM0` (by default, the script uses the only USB serial port)

## Settings

The WiFi of the device stays off, so it has no web page. A computer changes the settings with OSC messages on the serial port (see [Control over USB](https://puara.github.io/puara-module/usb_control.html)).

| Setting | Default | Value |
|---------|---------|-------|
| `channel` | 6 | Channel of the radio (1 to 13), the same on every board. 0 keeps the radio off. |
| `own_sensor` | 0 | 1 sends the sensor data of this board to the computer |

## Sensors on this Board

With `own_sensor` at 1, the board sends the messages `/Receiver_001/sensor` next to the messages of the other boards. Replace the dummy data in `loop()` with your sensors.

With the `channel` at 0, the device uses no radio at all. It then suits an instrument that stays connected to a computer, or a place that does not allow radios. The following messages select this mode, and the last one restarts the device:

```
/Receiver_001/settings/channel 0
/Receiver_001/settings/own_sensor 1
/Receiver_001/writesettings
/Receiver_001/reboot
```

## Limits

- The serial port carries about 270 messages of 40 bytes per second, for all the boards together. The receiver loses the messages over this limit, and prints their number.
- ESP-NOW packets are not encrypted, and any ESP32 on the same channel can send messages to the receiver. To accept only known boards, compare `packet.source` in `onPacket()`.
