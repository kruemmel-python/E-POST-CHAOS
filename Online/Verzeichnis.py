"""Opt-in-Verzeichnis für E-POST CHAOS. Keine Rauminhalte, Passwörter oder Einladungen."""
import argparse
import asyncio
import ipaddress
import socket
import time

PORT = 47934


class Directory(asyncio.DatagramProtocol):
    def __init__(self):
        self.rooms = {}
        self.transport = None

    def connection_made(self, transport):
        self.transport = transport

    def datagram_received(self, data, source):
        now = time.monotonic()
        ip = source[0]
        self.rooms = {k: v for k, v in self.rooms.items() if v[1] > now}
        if len(data) == 15 and data[:4] == b"EP14":
            if data[4] >= 100 or data[5] >= 100 or data[6] > 8 or data[13]>6 or data[14]>3 or not data[7:12].isdigit() or data[12] > 1:
                return
            if len(self.rooms) < 32 or ip in self.rooms:
                self.rooms[ip] = data, now+6
        elif len(data)==32 and data[:2] == b"QA" and data[2] < len(self.rooms):
            # One response per query. Never direct clients to an address from the payload.
            address, (advert, _) = list(self.rooms.items())[data[2]]
            self.transport.sendto(socket.inet_aton(address)+advert, source)


async def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bind", type=ipaddress.IPv4Address, default="127.0.0.1")
    args = parser.parse_args()
    transport, _ = await asyncio.get_running_loop().create_datagram_endpoint(
        Directory, local_addr=(str(args.bind), PORT))
    try:
        print(f"Verzeichnis auf {args.bind}, UDP {PORT}. Strg+C beendet es.", flush=True)
        await asyncio.Event().wait()
    finally:
        transport.close()


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
