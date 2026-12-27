"""Forward the OSC messages of the receiver board from its serial port to a UDP port."""
import argparse
import socket
import sys

import serial
from serial.tools import list_ports

END, ESC = b"\xc0", b"\xdb"

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("-p", "--port",
    help="Serial port of the receiver, for example COM3 or /dev/ttyACM0 (default: the only USB serial port)")
parser.add_argument("-a", "--osc-address", default="127.0.0.1",
    help="IP address that receives the OSC messages (default: this computer)")
parser.add_argument("-o", "--osc-port", type=int, default=9001,
    help="UDP port that receives the OSC messages (default: 9001)")
arguments = parser.parse_args()

if arguments.port is None:
    ports = [info.device for info in list_ports.comports() if info.vid is not None]
    if len(ports) != 1:
        sys.exit(f"Choose a serial port with --port. USB serial ports found: {', '.join(ports) or 'none'}")
    arguments.port = ports[0]

udp = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
destination = (arguments.osc_address, arguments.osc_port)

with serial.Serial(arguments.port, 115200) as port:
    print(f"Forwarding {arguments.port} to {arguments.osc_address}:{arguments.osc_port} (Ctrl+C to stop)")
    try:
        while True:
            data = port.read_until(END)[:-1]
            packet = data.replace(ESC + b"\xdc", END).replace(ESC + b"\xdd", ESC)
            # The text that the board prints also arrives here, between two frames. Only an
            # OSC packet holds a null byte.
            if packet[:1] in (b"/", b"#") and b"\0" in packet and len(packet) % 4 == 0:
                udp.sendto(packet, destination)
    except KeyboardInterrupt:
        pass
