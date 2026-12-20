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
            tag = b"EP14" + bytes([99, 99, 8]) + b"45678\x01\x02\x03"
            await loop.sock_sendto(sock, tag, endpoint)
            await loop.sock_sendto(sock, b"QA" + bytes(30), endpoint)
            data, _ = await asyncio.wait_for(loop.sock_recvfrom(sock, 32), 2)
            if data != socket.inet_aton("127.0.0.1")+tag:
                raise RuntimeError("Verzeichnis antwortet falsch")
            print("UDP-Verzeichnis, Quell-IP, Modus, Arena und Passwortflag OK")
        finally:
            service.close()


def core_probe(args):
    room = Server.Room(args)
    core = room.core
    if (core.cast, core.arenas, core.rules) != (100, 100, 100):
        raise RuntimeError("Veralteter Spielkern")
    count = 0
    for i in range(core.rules):
        args.modus = i
        args.arena = i % core.arenas
        args.ki = i % 20
        core.lobby(args)
        core.lib.epc_seat(1, 99, 1)
        core.lib.epc_begin(900+i)
        for t in range(720):
            phase = core.lib.epc_step(2 if t % 100 < 15 else 1, 1, 1, 0)
            if t % 60 == 0:
                packet = core.snapshot(1)
                if packet[:5] != bytes([83, 14, phase, i, args.arena]):
                    raise RuntimeError(f"Falsches Netzbild bei Modus {i}")
                count += 1
            if phase == 3:
                break
    print(f"{core.rules} Modi und {core.arenas} Arenen, {count} Netzbilder aus dem nativen Kern OK")
    for args.modus in (0, 9):
        core.lobby(args)
        lib = core.lib
        lib.epc_seat(1, 99, 1)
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
        lib.epc_seat(1, 99, 1)
        if lib.epc_controllers(0) != 2:
            raise RuntimeError("Wiederherstellung des Spielplatzes fehlt")
    print("KI-Ersatz, Inaktivität und Rückkehr in Einzelkampf und Firmenpokal OK")
    for args.modus in (0,1,2):
        core.lobby(args)
        lib.epc_seat(1,99,1)
        lib.epc_begin(762)
        for _ in range(220):
            lib.epc_step(1,1,1,0)
        data = core.snapshot(1)
        ident = struct.unpack_from("<i",data,16)[0]
        frame = struct.unpack_from("<i",data,60)[0]
        if (lib.epc_rewind(1,frame-12,ident,5) or lib.epc_rewind(1,frame-11,ident+1,5)
                or not lib.epc_rewind(1,frame-11,ident,5) or lib.epc_rewind(1,frame-11,ident,5)
                or core.snapshot(1)==data):
            raise RuntimeError(f"Vierer-Rollback bei Modus {args.modus}, Tick {frame}")
    print("Vierer-Rollbacks nach 12 Ticks, alte Runde und doppelte Eingaben OK")
    args.modus = 9
    for size in (4,8,16,32,64):
        core.lobby(args)
        lib.epc_seat(1,47,1)
        if not lib.epc_prepare(size, 0) or core.bracket()[0] != size:
            raise RuntimeError("Fehler im dedizierten Turnierplan")
    args.modus = 0
    core.lobby(args)
    lib.epc_seat(1,47,1)
    lib.epc_prepare(0, 1)
    lib.epc_begin(762)
    if lib.epc_live_seat(3, 1)<0 or not lib.epc_controllers(0)&8 or lib.epc_live_seat(3, 1)>=0:
        raise RuntimeError("Nachrücken in laufende Partie fehlgeschlagen")
    print("Fünf Turniergrößen und Nachrücken in einen freien KI-Platz OK")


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
            Server.write_invite(path, f"EPOST14|127.0.0.1|47931|{room.code}|{pin}")
            job = "Dediziert8" if args.acht else "Dediziert"
            env = dict(os.environ, EPOST_NET_TEST=job, APPDATA=str(tmp))
            env.pop("EPOST_TEST", None)
            app = await asyncio.create_subprocess_exec(str(test.spiel.resolve()), env=env, cwd=tmp,
                creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
            try:
                status = await asyncio.wait_for(app.wait(), 25)
            finally:
                if app.returncode is None:
                    app.terminate()
                    await app.wait()
            log = (tmp / f"Netz-{job}.txt").read_text("utf8")
            if status or "OK 0" not in log:
                raise RuntimeError(log)
            print(log)
            path.unlink()
            return
        r, w = await connect(port, pin)
        send(w, b"EPOST14-" + room.code.encode())
        if await asyncio.wait_for(r.read(1), 3):
            raise RuntimeError("Passwort fehlt und Zugang wurde trotzdem gewährt")
        w.close()
        r, w = await connect(port, pin)
        send(w, b"EPOST14-" + room.code.encode() + room.suffix)
        ack = await receive(r, b"P")
        if len(ack)!=18 or ack[:2]!=b"P1":
            raise RuntimeError("Kein Spielplatz")
        send(w, b"UProbe")
        send(w, b"I"+os.urandom(16).hex().encode())
        if await receive(r,b"i") != b"i1":
            raise RuntimeError("Saisonprofil nicht zugewiesen")
        send(w, b"Z"+struct.pack("<BHHB", 106, 1279, 719, 99))
        world = await receive(r,b"Z")
        if world[7:13] != struct.pack("<BHHB", 106, 1279, 719, 99):
            raise RuntimeError("Weltposition falsch übermittelt")
        send(w, b"C\x20")
        send(w, b"A\x01")
        while (await receive(r, b"S"))[2] == 0:
            pass
        # Simulate the intended unannounced loss. TLS close_notify races the
        # next full-duplex frame and would test an orderly shutdown instead.
        w.transport.abort()
        await w.wait_closed()
        await asyncio.sleep(.2)
        r, w = await connect(port, pin)
        send(w, b"R"+ack[2:])
        again = await receive(r, b"P")
        if again[:2] != ack[:2] or again == ack:
            raise RuntimeError("Wiedereinstieg gescheitert")
        send(w, b"X")
        await w.drain()
        await asyncio.wait_for(r.read(),3)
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


async def mass_probe(root, args, cert, pin):
    args.acht, args.minimum, args.modus = True, 8, 2
    args.tribuene, args.teams = True, "ABABABAB"
    args.moderation = root/"Zugang.txt"
    args.moderation.write_text("", "utf8")
    room = Server.Room(args)
    lib = room.core.lib
    V = Server.VECTOR
    for kind in (0, 1, 2, 3, 46, 49, 60, 79):
        args.modus = kind
        room.core.lobby(args)
        if not lib.epc_mass_begin(V(*range(92,100)), V(*[0,1]*4), 255):
            raise RuntimeError(f"Großkampf {kind} nicht gestartet")
        for tick in range(120):
            lib.epc_mass_step(V(*[0,2]*4), 255)
        if (lib.epc_mass_rewind(7,108,5) or not lib.epc_mass_rewind(7,109,5)
                or lib.epc_mass_rewind(7,109,5)):
            raise RuntimeError(f"Rollback-Fenster oder Mehrfacheingabe bei {kind}")
        if kind == 79 and (lib.epc_mass_seat(0,0) != 10 or lib.epc_mass_seat(0,1) != 0
                           or any(lib.epc_mass_seat(i,1) != 1 for i in range(1,8))):
            raise RuntimeError("Ralf gegen sieben mit falscher Teamverteilung")
        if not lib.epc_mass_view(room.core.buf, Server.LIMIT):
            raise RuntimeError("Fehlendes Acht-Spieler-Bild")
        base = lib.epc_mass_view(room.core.buf, Server.LIMIT)
        legacy = room.core.buf.raw[:base]
        extended = lib.epc_mass_view_ex(room.core.buf, Server.LIMIT)
        if extended != base+35 or room.core.buf.raw[:base] != legacy or room.core.buf.raw[base:base+3] != bytes((168,2,5)):
            raise RuntimeError("Versionskennung oder Altformat im Großkampf")
    args.modus = 2
    room.core.lobby(args)
    print("Alle acht Varianten im Großkampf mit acht Plätzen und Eingabe-Rollback simuliert")
    listener = await asyncio.start_server(room.accept, "127.0.0.1", 0, ssl=cert)
    port = listener.sockets[0].getsockname()[1]
    loop = asyncio.create_task(room.run())
    clients = {}
    try:
        for i in (*Server.MASS,*Server.WATCHERS):
            r,w = await connect(port,pin)
            clients[i] = r,w
            send(w, (b"EPOST14-" if i in Server.MASS else b"WATCH14-")+room.code.encode()+room.suffix)
            if (await receive(r,b"P"))[1] != i+48:
                raise RuntimeError(f"Platz {i} nicht zugewiesen")
            if i in Server.MASS:
                if i == 0:
                    send(w, b"Q\0")
                    if await receive(r, b"Q") != b"Q\0":
                        raise RuntimeError("Erweiterung nicht bestaetigt")
                    send(w, b"q\x08")
                send(w,b"C"+bytes([92+Server.MASS.index(i)]))
                send(w,b"A\x01")
            else:
                send(w,b"T\x03")
        expected = b"Z"
        for index,identity in enumerate(Server.WORLD):
            pos = struct.pack("<BHHB",106,1279-(50*index if index<8 else 32*index),719,99-index)
            send(clients[identity][1],b"Z"+pos)
            expected += pos
        async def verify_world():
            while (await receive(clients[31][0],b"Z")) != expected:
                pass
        await asyncio.wait_for(verify_world(),2)
        print("Campus mit 32 getrennten Positionen im letzten Raum OK")
        send(clients[0][1], b"T\x05")
        send(clients[0][1], b"V"+bytes(320))
        if (await receive(clients[1][0],b"V")) != b"V"+bytes(321):
            raise RuntimeError("Flüstern auf 50 Pixel nicht angekommen")
        try:
            await asyncio.wait_for(receive(clients[9][0],b"V"),.18)
        except asyncio.TimeoutError:
            pass
        else:
            raise RuntimeError("Flüstern in 350 Pixel Entfernung mitgehört")
        print("Flüstern mit Entfernungstest OK")
        for prefix in (b"WATCH14-",b"EPOST14-"):
            r,w = await connect(port,pin)
            send(w,prefix+room.code.encode()+room.suffix)
            if await asyncio.wait_for(r.read(1),2):
                raise RuntimeError("Überbuchung möglich")
            w.close()
        async def watch(r):
            while True:
                data = await receive(r,b"J")
                if data[2]:
                    if data[1:7]!=bytes((1,1,0,1,2,args.arena)) or len(data)<240:
                        raise RuntimeError("Ungültiges Großkampf-Netzbild")
                    return len(data)
        lengths = await asyncio.gather(*(watch(r) for r,w in clients.values()))
        if lengths[0] != lengths[1]+35 or len(set(lengths[1:])) != 1:
            raise RuntimeError("Unterschiedliche Formate bei aktiven Teilnehmern und Zuschauern")
        send(clients[4][1], b"V"+bytes(320))
        if (await receive(clients[31][0],b"V")) != b"V"+bytes(320)+bytes([4]):
            raise RuntimeError("Zuschauerkanal fehlerhaft")
        args.moderation.write_text("mute 127.0.0.1", "utf8")
        room.reload_rules()
        if len(room.peers)!=32 or not all(p.muted for p in room.peers.values()):
            raise RuntimeError("Stummschaltung fehlgeschlagen")
        await asyncio.sleep(.025)
        args.moderation.write_text("ban 127.0.0.1","utf8")
        room.reload_rules()
        if any(p.active for p in room.peers.values()):
            raise RuntimeError("Sperre wirkungslos")
        print("TLS mit 8 Spielern + 24 Zuschauern, Kapazitätsgrenze, Sprachkanal und Live-Moderation OK")
    finally:
        listener.close()
        await listener.wait_closed()
        for r,w in clients.values():
            w.close()
        loop.cancel()
        results = await asyncio.gather(loop, return_exceptions=True)
        for value in results:
            if isinstance(value, Exception):
                raise value


def score_probe(tmp):
    ledger = tmp/"Saison.dat"
    season = Server.Ledger(ledger, "Test-1")
    a = season.enroll(os.urandom(16).hex().encode())
    b = season.enroll(os.urandom(16).hex().encode())
    if not a or not b or season.enroll(b"kurz"):
        raise RuntimeError("Fehler bei der Identitätsprüfung")
    season.finish({a:b"Max", b:b"Eva"}, b)
    season.finish({a:b"Max", b:b"Eva"}, "", True)
    again = Server.Ledger(ledger, "Test-1")
    if again.data["Test-1"][b] != ["Eva",2,1,4] or again.data["Test-1"][a][3] != 1:
        raise RuntimeError("Saisonpunkte fehlerhaft")
    if Server.Ledger(ledger,"Test-2").packet()[-1] != 0:
        raise RuntimeError("Saisons nicht getrennt")
    altered = ledger.read_bytes().replace(b"Eva",b"Uta")
    ledger.write_bytes(altered)
    try:
        Server.Ledger(ledger,"Test-1")
    except ValueError:
        print("Saisonwertung, getrennter Saisonstart und Ablehnung veränderter Stände OK")
    else:
        raise RuntimeError("Veränderter Saisonstand irrtümlich akzeptiert")


async def run(test):
    await directory_probe()
    args = Server.options().parse_args(["--kern", str(test.kern), "--wartezeit", "2", "--bereit"])
    core_probe(args)
    args.modus = 0
    args.arena = 99
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        score_probe(root)
        args.rangliste = root/"Rangliste.dat"
        if not test.spiel:
            args.passwort = root/"Passwort"
            args.passwort.write_bytes(os.urandom(8).hex().encode())
        ctx, pin = Server.context(*Server.certificate(root, test.openssl))
        await asyncio.wait_for(network_probe(root, args, ctx, pin, test), 35)
        if test.spiel:
            args.acht, args.modus = True, 46
            await asyncio.wait_for(network_probe(root,args,ctx,pin,test),35)
        else:
            await asyncio.wait_for(mass_probe(root,args,ctx,pin),25)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--spiel", type=Path)
    parser.add_argument("--port", type=int, default=47931)
    parser.add_argument("--kern", type=Path, default=Server.HERE / Server.NAME)
    parser.add_argument("--openssl", default="openssl")
    asyncio.run(run(parser.parse_args()))
