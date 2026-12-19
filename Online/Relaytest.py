"""Lokale Relay-Prüfung. Das optionale Spiel startet nur seine integrierten Loopback-Tests."""
import argparse
import asyncio
import os
from pathlib import Path
import subprocess
import tempfile
import Relay

LOCAL = "127.0.0.1"
HIDDEN = getattr(subprocess, "CREATE_NO_WINDOW", 0)


async def until(condition, message):
    for _ in range(250):
        if condition():
            return
        await asyncio.sleep(.02)
    raise RuntimeError(message)


async def echo(reader, writer):
    try:
        while data := await reader.read(4096):
            writer.write(data)
            await writer.drain()
    finally:
        await Relay.close(writer)


async def game_check(exe, temp):
    async def launch(job):
        env = dict(os.environ, EPOST_NET_TEST=job, APPDATA=str(temp))
        env.pop("EPOST_TEST", None)
        env.pop("EPOST_WINDOW_TEST", None)
        return await asyncio.create_subprocess_exec(
            str(exe), cwd=temp, env=env, creationflags=HIDDEN)

    async def finish(process):
        try:
            if await asyncio.wait_for(process.wait(), 40):
                raise RuntimeError(f"Spielprozess gescheitert mit {process.returncode}")
        finally:
            if process.returncode is None:
                process.terminate()
                await process.wait()

    invite = temp / "Aktuell.tmp"
    host = await launch("Pruefhost")
    try:
        await until(lambda: invite.exists() and invite.stat().st_size, "Testhost fehlt")
        # Host and guest share a machine here. Keep code, pin and TLS entirely unchanged.
        text = invite.read_text("utf8").replace("|127.0.0.1|", "|127.0.0.2|")
        invite.write_text(text, "utf8")
        (temp / "Messen.tmp").touch()
        await finish(await launch("Messung"))
        log = (temp / "Netz-Messung.txt").read_text("utf8")
        if "240 Antworten TLS 1.3" not in log:
            raise RuntimeError(log)
        print(log.strip())
    finally:
        (temp / "Ende.tmp").touch()
        await finish(host)


async def check(temp, args):
    cert, key = temp / "lokal.pem", temp / "lokal.key"
    subprocess.run([args.openssl, "req", "-x509", "-newkey", "rsa:2048", "-nodes", "-days", "1",
                    "-subj", "/CN=localhost", "-addext", "subjectAltName=IP:127.0.0.1",
                    "-keyout", key.name, "-out", cert.name], cwd=temp, check=True,
                   stderr=subprocess.PIPE, creationflags=HIDDEN)
    Relay.create_access(temp)
    room = Relay.Room(temp)
    ctx = Relay.context(cert)
    service = await asyncio.start_server(room.accept, LOCAL, 0, ssl=Relay.context(cert, key))
    endpoint = service.sockets[0].getsockname()[:2]
    remote = None
    if args.spiel:
        Relay.GAME = (LOCAL, args.port)
        front = ("127.0.0.2", args.port)
    else:
        remote = await asyncio.start_server(echo, LOCAL, 0)
        Relay.GAME = remote.sockets[0].getsockname()[:2]
        front = (LOCAL, 0)
    guest_auth = Relay.ticket(temp / "Gast.txt")
    host_auth = Relay.ticket(temp / "Host.txt")
    server = await asyncio.start_server(lambda r, w: Relay.guest(r, w, endpoint, ctx, guest_auth), *front)
    local = server.sockets[0].getsockname()[:2]
    workers = [asyncio.create_task(Relay.host_slot(endpoint, ctx, host_auth)) for _ in range(Relay.SLOTS)]
    try:
        await until(lambda: len(room.pending) == Relay.SLOTS, "Host-Brücke fehlt")
        reader, writer = await Relay.open_relay(endpoint, ctx, b"G"+host_auth)
        if await asyncio.wait_for(reader.read(1), 3) or len(room.pending) != Relay.SLOTS:
            raise RuntimeError("Fehlerhafte Zugangsdatei akzeptiert")
        await Relay.close(writer)
        if args.spiel:
            await game_check(args.spiel.resolve(), temp)
        else:
            async def through(i):
                reader, writer = await asyncio.open_connection(*local)
                payload = bytes([i]) + os.urandom(100000)
                writer.write(payload)
                await writer.drain()
                if await asyncio.wait_for(reader.readexactly(len(payload)), 5) != payload:
                    raise RuntimeError("Daten verändert")
                await Relay.close(writer)
            await asyncio.gather(*(through(i) for i in range(Relay.SLOTS)))
            await until(lambda: len(room.pending)==Relay.SLOTS, "Frei gewordene Plätze fehlen")
            await through(7)
        print("TLS-Vermittlung, getrennte Zugänge und Datenübertragung OK")
    finally:
        for worker in workers:
            worker.cancel()
        await asyncio.gather(*workers, return_exceptions=True)
        for listener in (service, server, remote):
            if listener:
                listener.close()
                await listener.wait_closed()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--openssl", default="openssl")
    parser.add_argument("--spiel", type=Path)
    parser.add_argument("--port", type=int, default=47931)
    with tempfile.TemporaryDirectory() as root:
        asyncio.run(check(Path(root), parser.parse_args()))
