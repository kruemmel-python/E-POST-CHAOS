"""Lokale Integration von Verzeichnis, nativem Kern, TLS und optional Windows-Spiel."""
import argparse
import asyncio
import hashlib
import os
from pathlib import Path
import socket
import ssl
import struct
import subprocess
import tempfile

import Server
import Verzeichnis


async def directory_probe():
    loop = asyncio.get_running_loop()
    service, _ = await loop.create_datagram_endpoint(Verzeichnis.Directory, local_addr=("127.0.0.1", 0))
    endpoint = service.get_extra_info("sockname")
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        try:
            sock.setblocking(False)
            tag = b"EPC9" + bytes([28, 28, 3]) + b"45678\x01"
            await loop.sock_sendto(sock, tag, endpoint)
            await loop.sock_sendto(sock, b"Q9" + bytes(30), endpoint)
            data, _ = await asyncio.wait_for(loop.sock_recvfrom(sock, 32), 2)
            if data != socket.inet_aton("127.0.0.1")+tag:
                raise RuntimeError("Verzeichnis antwortet falsch")
            print("UDP-Verzeichnis, Quell-IP, Modus, Arena und Passwortflag OK")
        finally:
            service.close()


def core_probe(args):
    room = Server.Room(args)
    core = room.core
    if (core.cast, core.arenas, core.rules) != (33, 29, 29):
        raise RuntimeError("Veralteter Spielkern")
    count = 0
    for i in range(core.rules):
        args.modus = args.arena = i
        args.ki = i % 10
        core.lobby(args)
        core.lib.epc_seat(1, 32, 1)
        core.lib.epc_begin(900+i)
        for t in range(720):
            phase = core.lib.epc_step(2 if t % 100 < 15 else 1, 1, 1, 0)
            if t % 60 == 0:
                packet = core.snapshot(1)
                if packet[:5] != bytes([83, 9, phase, i, i]):
                    raise RuntimeError(f"Falsches Netzbild bei Modus {i}")
                count += 1
            if phase == 3:
                break
    print(f"{core.rules} Modi und {core.arenas} Arenen, {count} Netzbilder aus dem nativen Kern OK")
    for args.modus in (0, 9):
        core.lobby(args)
        lib = core.lib
        lib.epc_seat(1, 32, 1)
        lib.epc_begin(982)
        if lib.epc_controllers(0) != 2:
            raise RuntimeError("Aktiver Fernplatz fehlt")
        lib.epc_step(1, 1, 1, 2)
        if lib.epc_controllers(0) != 0:
            raise RuntimeError("KI übernimmt den inaktiven Platz nicht")
        lib.epc_step(2, 1, 1, 0)
        if lib.epc_controllers(0) != 2:
            raise RuntimeError("Kontrolle nach Eingabe fehlt")
        lib.epc_seat(1, -1, -1)
        if lib.epc_controllers(0) != 0:
            raise RuntimeError("Nach Abbruch fehlt die KI")
        lib.epc_seat(1, 32, 1)
        if lib.epc_controllers(0) != 2:
            raise RuntimeError("Wiederherstellung des Spielplatzes fehlt")
    print("KI-Ersatz, Inaktivität und Rückkehr in Einzelkampf und Firmenpokal OK")


async def connect(port, pin):
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
    context.check_hostname = False
    context.verify_mode = ssl.CERT_NONE  # ephemeral, verified against the locally issued pin below
    context.minimum_version = ssl.TLSVersion.TLSv1_3
    r, w = await asyncio.open_connection("127.0.0.1", port, ssl=context)
    cert = w.get_extra_info("ssl_object").getpeercert(True)
    if hashlib.sha256(cert).hexdigest().upper() != pin:
        w.close()
        raise RuntimeError("Unerwartetes Zertifikat")
    return r, w


def send(w, data):
    w.write(struct.pack("<H", len(data)) + data)


async def receive(r, kind):
    async with asyncio.timeout(6):
        while True:
            n, = struct.unpack("<H", await r.readexactly(2))
            packet = await r.readexactly(n)
            if packet[:1] == kind:
                return packet


async def network_probe(tmp, args, cert, pin, test):
    room = Server.Room(args)
    listener = await asyncio.start_server(room.accept, "127.0.0.1", test.port if test.spiel else 0, ssl=cert)
    port = listener.sockets[0].getsockname()[1]
    loop = asyncio.create_task(room.run())
    try:
        if test.spiel:
            path = tmp/"Server.tmp"
            Server.write_invite(path, f"EPOST9|127.0.0.1|47931|{room.code}|{pin}")
            env = dict(os.environ, EPOST_NET_TEST="Dediziert", APPDATA=str(tmp))
            env.pop("EPOST_TEST", None)
            app = await asyncio.create_subprocess_exec(str(test.spiel.resolve()), env=env, cwd=tmp,
                creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
            try:
                status = await asyncio.wait_for(app.wait(), 25)
            finally:
                if app.returncode is None:
                    app.terminate()
                    await app.wait()
            log = (tmp / "Netz-Dediziert.txt").read_text("utf8")
            if status or "OK 0" not in log:
                raise RuntimeError(log)
            print(log)
            return
        r, w = await connect(port, pin)
        send(w, b"EPOST9-" + room.code.encode())
        if await asyncio.wait_for(r.read(1), 3):
            raise RuntimeError("Passwort fehlt und Zugang wurde trotzdem gewährt")
        w.close()
        r, w = await connect(port, pin)
        send(w, b"EPOST9-" + room.code.encode() + room.suffix)
        ack = await receive(r, b"P")
        if len(ack)!=18 or ack[:2]!=b"P1":
            raise RuntimeError("Kein Spielplatz")
        send(w, b"UProbe")
        send(w, b"C\x20")
        send(w, b"A\x01")
        while (await receive(r, b"S"))[2] == 0:
            pass
        w.close()
        await w.wait_closed()
        await asyncio.sleep(.2)
        r, w = await connect(port, pin)
        send(w, b"R"+ack[2:])
        again = await receive(r, b"P")
        if again[:2] != ack[:2] or again == ack:
            raise RuntimeError("Wiedereinstieg gescheitert")
        send(w, b"X")
        w.close()
        await w.wait_closed()
        print("TLS 1.3, Passwort, Start, echte Trennung und Wiederaufnahme mit neuem Ticket OK")
    finally:
        listener.close()
        await listener.wait_closed()
        loop.cancel()
        results = await asyncio.gather(loop, return_exceptions=True)
        for value in results:
            if isinstance(value, Exception):
                raise value


async def run(test):
    await directory_probe()
    args = Server.options().parse_args(["--kern", str(test.kern), "--wartezeit", "2", "--bereit"])
    core_probe(args)
    args.modus = 0
    args.arena = 28
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        if not test.spiel:
            args.passwort = root/"Passwort"
            args.passwort.write_bytes(os.urandom(8).hex().encode())
        ctx, pin = Server.context(*Server.certificate(root, test.openssl))
        await asyncio.wait_for(network_probe(root, args, ctx, pin, test), 35)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--spiel", type=Path)
    parser.add_argument("--port", type=int, default=47931)
    parser.add_argument("--kern", type=Path, default=Server.HERE / Server.NAME)
    parser.add_argument("--openssl", default="openssl")
    asyncio.run(run(parser.parse_args()))
