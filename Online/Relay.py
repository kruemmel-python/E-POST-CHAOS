"""Optionale Vermittlung für einen privaten E-POST-CHAOS-Raum. Python 3.11+."""
import argparse
import asyncio
from contextlib import suppress
from pathlib import Path
import os
import secrets
import ssl

GAME = ("127.0.0.1", 47931)
LOCAL = GAME
PORT = 47933
SLOTS = 23
ERRORS = (OSError, EOFError, TimeoutError)


def create_access(folder):
    folder.mkdir(exist_ok=True, parents=True)
    for name in ("Host", "Gast"):
        path = folder / (name + ".txt")
        with os.fdopen(os.open(path, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o600), "wb") as file:
            file.write(secrets.token_hex(16).encode("ascii"))


def ticket(path):
    value = path.read_bytes().strip()
    if len(value) != 32:
        raise ValueError(f"{path} ist keine Zugangsdatei.")
    return value


def context(cert, key=None):
    if key:
        ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        ctx.load_cert_chain(cert, key)
    else:
        ctx = ssl.create_default_context(cafile=str(cert) if cert else None)
    ctx.minimum_version = ssl.TLSVersion.TLSv1_3
    return ctx


async def close(writer):
    writer.close()
    with suppress(*ERRORS):
        await asyncio.wait_for(writer.wait_closed(), 2)


async def bridge(left, right):
    async def pump(reader, writer):
        while data := await asyncio.wait_for(reader.read(16384), 75):
            writer.write(data)
            await asyncio.wait_for(writer.drain(), 10)

    tasks = (asyncio.create_task(pump(left[0], right[1])),
             asyncio.create_task(pump(right[0], left[1])))
    try:
        await asyncio.wait(tasks, return_when=asyncio.FIRST_COMPLETED)
    finally:
        for task in tasks:
            task.cancel()
        await asyncio.gather(*tasks, return_exceptions=True)


class Room:
    """Ein Dienst vermittelt genau einen Raum. Er kennt keine Spielcodes oder Zieladressen."""

    def __init__(self, folder):
        self.keys = {b"H": ticket(folder / "Host.txt"), b"G": ticket(folder / "Gast.txt")}
        self.pending = {}
        self.count = 0

    async def accept(self, reader, writer):
        self.count += 1
        try:
            # Each bridged pair has one offer and one guest TCP stream.
            if self.count > SLOTS*2+4:
                return
            request = await asyncio.wait_for(reader.readexactly(33), 5)
            kind = request[:1]
            if kind not in self.keys or not secrets.compare_digest(request[1:], self.keys[kind]):
                return
            if kind == b"H":
                if len(self.pending) >= SLOTS:
                    return
                future = asyncio.get_running_loop().create_future()
                self.pending[future] = (reader, writer)
                try:
                    # Refresh idle offers. A game connection is opened only after pairing.
                    finished = await asyncio.wait_for(future, 35)
                    await finished.wait()
                finally:
                    self.pending.pop(future, None)
            else:
                for offer, host in list(self.pending.items()):
                    self.pending.pop(offer)
                    if offer.done() or host[0].at_eof() or host[1].is_closing():
                        offer.cancel()
                        continue
                    finished = asyncio.Event()
                    offer.set_result(finished)
                    try:
                        host[1].write(b"+")
                        await host[1].drain()
                        await bridge(host, (reader, writer))
                    finally:
                        finished.set()
                    break
        except ERRORS:
            pass
        finally:
            self.count -= 1
            await close(writer)


async def open_relay(endpoint, tls, auth):
    stream = await asyncio.wait_for(asyncio.open_connection(*endpoint, ssl=tls), 8)
    stream[1].write(auth)
    return stream


async def host_slot(endpoint, tls, auth, offset=0):
    await asyncio.sleep(.2 * offset)
    while True:
        delay = .2
        try:
            relay = await open_relay(endpoint, tls, b"H" + auth)
            try:
                if await asyncio.wait_for(relay[0].readexactly(1), 40) == b"+":
                    game = await asyncio.wait_for(asyncio.open_connection(*GAME), 4)
                    try:
                        await bridge(relay, game)
                    finally:
                        await close(game[1])
            finally:
                await close(relay[1])
        except ssl.SSLCertVerificationError:
            raise
        except ERRORS:
            delay = 1.5
        await asyncio.sleep(delay)


async def guest(reader, writer, endpoint, tls, auth):
    try:
        relay = await open_relay(endpoint, tls, b"G" + auth)
        try:
            await bridge((reader, writer), relay)
        finally:
            await close(relay[1])
    except ssl.SSLCertVerificationError:
        print("Zertifikat der Vermittlung ungültig.")
    except ERRORS:
        pass
    finally:
        await close(writer)


async def main():
    parser = argparse.ArgumentParser(description=__doc__)
    modes = parser.add_subparsers(dest="mode", required=True)
    modes.add_parser("zugang").add_argument("ordner", type=Path)
    service = modes.add_parser("dienst")
    service.add_argument("ordner", type=Path)
    service.add_argument("zertifikat", type=Path)
    service.add_argument("schluessel", type=Path)
    service.add_argument("--bind", default="127.0.0.1")
    service.add_argument("--port", type=int, default=PORT)
    for name in ("host", "gast"):
        client = modes.add_parser(name)
        client.add_argument("server")
        client.add_argument("datei", type=Path)
        client.add_argument("--ca", type=Path)
        client.add_argument("--port", type=int, default=PORT)
    args = parser.parse_args()
    if args.mode == "zugang":
        create_access(args.ordner)
        print("Host.txt und Gast.txt erstellt. Nur die jeweils benötigte Datei vertraulich weitergeben.")
        return
    if args.mode == "dienst":
        room = Room(args.ordner)
        tls = context(args.zertifikat, args.schluessel)
        server = await asyncio.start_server(room.accept, args.bind, args.port, ssl=tls,
                                            ssl_handshake_timeout=6, backlog=SLOTS*2+4)
    else:
        options = ((args.server, args.port), context(args.ca), ticket(args.datei))
        if args.mode == "host":
            print("Host-Brücke läuft. Privaten Raum öffnen und mit K die Relay-Einladung kopieren.")
            await asyncio.gather(*(host_slot(*options, offset=i) for i in range(SLOTS)))
            return
        server = await asyncio.start_server(lambda r, w: guest(r, w, *options), *LOCAL, backlog=30)
    async with server:
        print("Bereit auf", server.sockets[0].getsockname(), " •  Strg+C beendet die Vermittlung")
        await server.serve_forever()


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
    except (ValueError, OSError) as exc:
        raise SystemExit(f"Vermittlung fehlgeschlagen. {exc}") from exc
