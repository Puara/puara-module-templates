"""Exchange OSC messages between a device with a Bluetooth serial port and UDP ports."""
import argparse
import asyncio
import sys

from bleak import BleakClient, BleakScanner
from bleak.exc import BleakError

# Nordic UART Service, the serial port of Bluetooth Low Energy
TO_DEVICE = "6e400002-b5a3-f393-e0a9-e50e24dcca9e"
FROM_DEVICE = "6e400003-b5a3-f393-e0a9-e50e24dcca9e"

END, ESC = b"\xc0", b"\xdb"

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("-n", "--name", default="Puara_001",
    help="Name of the device (default: Puara_001)")
parser.add_argument("-k", "--passkey", type=int,
    help="Linux only: pair with this passkey at each connection. The other systems ask for it in a window.")
parser.add_argument("-a", "--osc-address", default="127.0.0.1",
    help="IP address that receives the messages of the device (default: this computer)")
parser.add_argument("-o", "--osc-port", type=int, default=9001,
    help="UDP port that receives the messages of the device (default: 9001)")
parser.add_argument("-l", "--listen-port", type=int, default=9002,
    help="UDP port of this computer for the messages to the device (default: 9002)")
arguments = parser.parse_args()
pair_here = arguments.passkey is not None and sys.platform == "linux"


def is_osc(packet):
    return packet[:1] in (b"/", b"#") and b"\0" in packet and len(packet) % 4 == 0


def encode(packet):
    return END + packet.replace(ESC, ESC + b"\xdd").replace(END, ESC + b"\xdc") + END


class Decoder:
    """Finds the OSC packets in the data of the device"""

    def __init__(self, received):
        self.received = received
        self.buffer = bytearray()

    def add(self, data):
        self.buffer += data
        *frames, rest = self.buffer.split(END)
        self.buffer = bytearray(rest)
        for frame in frames:
            packet = bytes(frame).replace(ESC + b"\xdc", END).replace(ESC + b"\xdd", ESC)
            if is_osc(packet):
                self.received(packet)


class FromUDP(asyncio.DatagramProtocol):
    """Keeps the messages of the other programs until the device receives them"""

    def __init__(self, queue):
        self.queue = queue

    def datagram_received(self, data, address):
        if is_osc(data) and not self.queue.full():
            self.queue.put_nowait(data)


async def call_bluez(path, interface, method, *values, agent=None):
    """Calls a function of the Bluetooth service of Linux"""
    from dbus_fast import BusType, DBusError
    from dbus_fast.aio import MessageBus

    bus = await MessageBus(bus_type=BusType.SYSTEM).connect()

    async def call(path, interface, method, *values):
        proxy = bus.get_proxy_object("org.bluez", path, await bus.introspect("org.bluez", path))
        await getattr(proxy.get_interface(interface), "call_" + method)(*values)

    try:
        if agent is not None:
            bus.export("/puara/agent", agent)
            await call("/org/bluez", "org.bluez.AgentManager1", "register_agent", "/puara/agent", "KeyboardOnly")
        await call(path, interface, method, *values)
    except DBusError as error:
        raise BleakError(error.text) from error
    finally:
        bus.disconnect()


async def pair_on_linux(device, passkey):
    from dbus_fast.service import ServiceInterface, method

    class Agent(ServiceInterface):
        """Gives the passkey to the Bluetooth service"""

        @method()
        def RequestPasskey(self, path: "o") -> "u":
            return passkey

        @method()
        def Cancel(self):
            pass

        @method()
        def Release(self):
            pass

    try:
        await call_bluez(device.details["path"], "org.bluez.Device1", "pair", agent=Agent("org.bluez.Agent1"))
    except BleakError as error:
        raise BleakError(f"the pairing failed ({error}). Check the passkey.") from error


async def forget_on_linux(device):
    path = device.details["path"]
    await call_bluez(path.rsplit("/", 1)[0], "org.bluez.Adapter1", "remove_device", path)


async def exchange(device, udp, to_device):
    """Returns when the device disconnects"""
    disconnected = asyncio.Event()
    decoder = Decoder(lambda packet: udp.sendto(packet, (arguments.osc_address, arguments.osc_port)))
    async with BleakClient(device, lambda _: disconnected.set(), timeout=30) as client:
        if pair_here:
            await pair_on_linux(device, arguments.passkey)
        await client.start_notify(FROM_DEVICE, lambda _, data: decoder.add(data))

        async def send(packet):
            data = encode(packet)
            size = client.services.get_characteristic(TO_DEVICE).max_write_without_response_size
            for start in range(0, len(data), size):
                # The device confirms each part, so none of them gets lost
                await client.write_gatt_char(TO_DEVICE, data[start:start + size], response=True)

        # The first message makes the system ask for the passkey
        await send(b"/*/ping\0,\0\0\0")
        print(f"Connected to {arguments.name}. Forwarding to {arguments.osc_address}:{arguments.osc_port}, "
              f"and from the port {arguments.listen_port} (Ctrl+C to stop)")
        stop = asyncio.ensure_future(disconnected.wait())
        try:
            while not disconnected.is_set():
                packet = asyncio.ensure_future(to_device.get())
                await asyncio.wait({packet, stop}, return_when=asyncio.FIRST_COMPLETED)
                if packet.done():
                    await send(packet.result())
                else:
                    packet.cancel()
        finally:
            stop.cancel()
    print(f"{arguments.name} disconnected")


async def main():
    to_device = asyncio.Queue(maxsize=256)
    udp, _ = await asyncio.get_running_loop().create_datagram_endpoint(
        lambda: FromUDP(to_device), local_addr=("127.0.0.1", arguments.listen_port))

    print(f"Looking for {arguments.name}")
    while True:
        device = await BleakScanner.find_device_by_name(arguments.name, timeout=10)
        if device is None:
            print(f"{arguments.name} not found. Check its name, and that it is on.")
            continue
        try:
            if pair_here and device.details["props"].get("Paired"):
                # start again with a new key
                await forget_on_linux(device)
                continue
            await exchange(device, udp, to_device)
        except (BleakError, TimeoutError, asyncio.TimeoutError) as error:
            print(f"Could not connect to {arguments.name}: {str(error) or 'no answer'}")
            print("If this continues, remove the device from the Bluetooth settings of the computer and pair it again.")
            await asyncio.sleep(2)


try:
    asyncio.run(main())
except KeyboardInterrupt:
    pass
