"""Privater, dedizierter Spielserver mit nativem KR-Spielkern. Python 3.11+."""
from __future__ import annotations

import argparse
import asyncio
import ctypes
from dataclasses import dataclass, field
import hashlib
import ipaddress
import os
from pathlib import Path
import secrets
import socket
import ssl
import struct
import subprocess
import tempfile
import time

from Saison import Ledger

NAME = "EPostServer.dll" if os.name == "nt" else "libepostserver.so"
HERE = Path(__file__).resolve().parent
PORT, LISTING = 47931, 47934
PLAYERS = (1, 2, 3)
WATCHERS = (4, 5, *range(10,32))
MASS = (0,1,2,3,6,7,8,9)
WORLD = MASS + WATCHERS
VECTOR = ctypes.c_int * 8
LIMIT = 16384


def certificate(directory, openssl="openssl"):
    """Generate an ephemeral server certificate in a private temporary directory."""
    cert, key = directory / "room.pem", directory / "room.key"
    subprocess.run([openssl, "req", "-x509", "-newkey", "ec", "-pkeyopt",
                    "ec_paramgen_curve:prime256v1", "-nodes", "-days", "7", "-subj",
                    "/CN=E-POST CHAOS", "-out", cert.name, "-keyout", key.name],
                   cwd=directory, check=True, stderr=subprocess.PIPE,
                   creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    return cert, key


def context(cert, key):
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    ctx.minimum_version = ssl.TLSVersion.TLSv1_3
    ctx.num_tickets = 0
    ctx.load_cert_chain(cert, key)
    der = ssl.PEM_cert_to_DER_cert(cert.read_text("ascii"))
    return ctx, hashlib.sha256(der).hexdigest().upper()


def sized(data):
    return bytes([len(data)]) + data


def write_invite(path, invite):
    with os.fdopen(os.open(path, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o600), "w") as out:
        out.write(invite)


class Core:
    """Load only the selected colocated simulation library. One game per process."""
    def __init__(self, path):
        self.lib = ctypes.CDLL(str(path.resolve()))
        self.buf = ctypes.create_string_buffer(LIMIT)
        self.version, self.cast, self.arenas, self.rules = (self.lib.epc_count(i) for i in range(4))
        if self.version != 14:
            raise RuntimeError("Serverkern benötigt Protokoll 14.")
        self.lib.epc_mass_view.argtypes = [ctypes.c_void_p, ctypes.c_int]
        self.lib.epc_mass_view_ex.argtypes = [ctypes.c_void_p, ctypes.c_int]
        for cancel in (self.lib.epc_mass_cancel, self.lib.epc_cancel):
            cancel.argtypes = [ctypes.c_int]
            cancel.restype = None
        self.lib.epc_view.argtypes = [ctypes.c_int, ctypes.c_void_p, ctypes.c_int]
        self.lib.epc_view_ex.argtypes = self.lib.epc_view.argtypes
        self.lib.epc_cup.argtypes = [ctypes.c_void_p, ctypes.c_int]

    def lobby(self, args):
        if not self.lib.epc_lobby(args.modus, args.arena, args.ki, args.leben, args.sekunden):
            raise ValueError("Ungültige Spielregeln.")

    def snapshot(self, slot, extended=False):
        export = self.lib.epc_view_ex if extended else self.lib.epc_view
        n = export(slot, self.buf, LIMIT)
        if not 0 < n <= LIMIT:
            raise RuntimeError("Netzbild außerhalb des Protokolls.")
        return self.buf.raw[:n]

    def bracket(self):
        n = self.lib.epc_cup(self.buf, LIMIT)
        return self.buf.raw[:n] if n else b"\0"


@dataclass
class Peer:
    writer: asyncio.StreamWriter
    id: int = -1
    token: bytes = field(default_factory=lambda: secrets.token_bytes(16))
    nick: bytes = b"Kollege"
    ready: bool = False
    vote: int = 0
    route: int = 0
    hero: int = 1
    keys: int = 1
    latest: int = 1
    combat: bool = False
    ping: int = 0
    jitter: int = 0
    sent: float = 0
    seq: int = 0
    activity: float = field(default_factory=time.monotonic)
    input_at: float = 0
    voice_at: float = 0
    voice_count: int = 0
    active: bool = True
    ip: str = ""
    muted: bool = False
    identity: str = ""
    pos: bytes = bytes(6)
    pos_at: float = 0

    def send(self, data, optional=False):
        if self.writer.is_closing():
            return
        backlog = self.writer.transport.get_write_buffer_size()
        if backlog > 32768:
            self.writer.close()
        elif not (optional and backlog > 0):
            self.writer.write(struct.pack("<H", len(data)) + data)


class Room:
    def __init__(self, args):
        self.args = args
        if args.turnier:
            args.modus = 9
        self.ladder = Ledger(args.rangliste, args.saison) if args.rangliste else None
        if getattr(args, "welt", None):
            if not self.ladder:
                raise ValueError("--welt benötigt --rangliste")
            self.ladder.federate(args.welt)
        self.entrants = {}
        self.last_pos = 0
        self.world_shown = False
        self.core = Core(args.kern)
        self.core.lobby(args)
        self.players = MASS if args.acht else PLAYERS
        if args.minimum > len(self.players):
            raise ValueError("Für mehr als drei Spieler --acht verwenden.")
        if args.acht and not self.core.lib.epc_mass_ok(args.modus):
            raise ValueError("--acht unterstützt die Modi 0, 1, 2, 3, 46, 49, 60 und 79.")
        self.heroes = list(range(8))
        self.teams = (args.teams if args.acht else "-"+args.teams).ljust(8,"-")
        self.groups = (args.gruppen if args.acht else "0"+args.gruppen).ljust(8,"0")
        self.bans, self.mutes = set(), set()
        self.next_rules = 0
        self.rules_stamp = None
        self.code = str(10000000 + secrets.randbelow(90000000))
        self.tag = str(10000 + secrets.randbelow(90000))
        self.suffix = b""
        if args.passwort:
            pwd = args.passwort.read_bytes().strip()
            if not 4 <= len(pwd) <= 48 or any(c in pwd for c in (b"|", b"\n", b"\t", b"\r")):
                raise ValueError("Passwort mit 4 bis 48 UTF-8-Bytes ohne | erforderlich.")
            self.suffix = b"|" + pwd
        self.peers = {}
        self.claims = {}
        self.reload_rules()
        self.attempts = []
        self.pending = 0
        self.phase = self.ready_at = self.result_at = self.last_status = 0
        self.public = bool(args.verzeichnis or args.lan)
        self.udp = None

    def reload_rules(self):
        path = self.args.moderation
        if not path:
            return
        try:
            stamp = path.stat().st_mtime_ns
            if stamp == self.rules_stamp:
                return
            if path.stat().st_size>65536:
                raise ValueError("Moderationsdatei zu groß")
            actions = {"ban": set(), "mute": set()}
            for line in path.read_text("utf-8-sig").splitlines():
                line = line.partition("#")[0].strip()
                if line:
                    action, address = line.split()
                    actions[action].add(str(ipaddress.IPv4Address(address)))
            self.bans, self.mutes = actions["ban"], actions["mute"]
            self.rules_stamp = stamp
            for peer in list(self.peers.values()):
                peer.muted = peer.ip in self.mutes
                if peer.ip in self.bans:
                    peer.active = False
                    peer.send(b"!")
                    peer.writer.close()
            self.claims = {k:v for k,v in self.claims.items() if v[1].ip not in self.bans}
        except (OSError, ValueError, KeyError) as err:
            if self.rules_stamp is None:
                raise ValueError("Moderationsdatei ungültig") from err
            print("Moderation unverändert, Datei prüfen.", flush=True)

    def connect(self, peer, data):
        if peer.ip in self.bans:
            return False
        peer.muted = peer.ip in self.mutes
        now = time.monotonic()
        if len(data) == 17 and data[:1] == b"R":
            claim = self.claims.pop(data[1:], None)
            if not claim or now >= claim[0]:
                return False
            old = claim[1]
            peer.id, peer.hero, peer.route = old.id, old.hero, old.route
            peer.identity, peer.nick = old.identity, old.nick
            if peer.id in self.peers:
                return False
        else:
            watch = data.startswith(b"WATCH14-")
            self.attempts = [at for at in self.attempts if now-at < 30]
            if len(self.attempts) >= 5 or (self.phase and not watch and not self.args.nachruecken):
                return False
            if not ((watch or data.startswith(b"EPOST14-")) and (
                    secrets.compare_digest(data[8:], self.code.encode() + self.suffix)
                    or self.public and secrets.compare_digest(data[8:], b"*"+self.suffix))):
                self.attempts.append(now)
                return False
            taken = set(self.peers) | {old.id for until, old in self.claims.values() if now < until}
            peer.id = next((i for i in (WATCHERS[:self.args.zuschauer] if watch else self.players) if i not in taken), -1)
            if peer.id < 0:
                return False
            peer.hero = MASS.index(peer.id) if not watch else 0
            if self.phase and not watch and self.args.acht:
                peer.id = next((i for i in MASS if i not in taken and
                                self.core.lib.epc_mass_seat(MASS.index(i),0) >= 0), -1)
                if peer.id < 0 or self.phase == 3:
                    return False
                peer.hero = self.heroes[MASS.index(peer.id)]
            elif self.phase and not watch:
                for i in PLAYERS:
                    if i not in taken and self.core.lib.epc_live_seat(i, 0) >= 0:
                        peer.id = i
                        peer.hero = self.core.lib.epc_live_seat(i, 1)
                        break
                else:
                    return False
        self.peers[peer.id] = peer
        self.place(peer)
        peer.send(b"P" + bytes([48+peer.id]) + peer.token)
        return True

    def place(self, peer):
        if self.args.acht:
            if peer.id in MASS and not self.phase:
                self.heroes[MASS.index(peer.id)] = peer.hero
        elif peer.id in PLAYERS:
            side = self.teams[peer.id]
            self.core.lib.epc_seat(peer.id, peer.hero, {"A": 0, "B": 1, "-": -1}[side])

    def voice(self, peer, data, now):
        if now - peer.voice_at >= 1:
            peer.voice_at, peer.voice_count = now, 0
        peer.voice_count += 1
        if peer.voice_count > 60:
            return
        for other in self.peers.values():
            if other.id == peer.id:
                continue
            if peer.id in WATCHERS or other.id in WATCHERS:
                permitted = self.args.tribuene and peer.id in WATCHERS and other.id in WATCHERS and peer.route == other.route == 3
            elif peer.route == 5:
                if other.route not in (0,5):
                    continue
                if self.phase:
                    permitted = self.core.lib.epc_near(MASS.index(peer.id),MASS.index(other.id))
                else:
                    room,x,y,_ = struct.unpack("<BHHB",peer.pos)
                    target,tx,ty,_ = struct.unpack("<BHHB",other.pos)
                    permitted = (room != 0 and room == target and now-peer.pos_at<1.1 and
                                 now-other.pos_at<1.1 and (x-tx)**2+(y-ty)**2<=260**2)
            elif 2 in (peer.route, other.route):
                groups = self.groups
                permitted = (peer.route == other.route == 2 and
                             groups[MASS.index(peer.id)] == groups[MASS.index(other.id)] != "0")
            elif 1 in (peer.route, other.route):
                side = (lambda i: self.core.lib.epc_mass_seat(MASS.index(i),1)) if self.args.acht else self.core.lib.epc_side
                permitted = side(peer.id) == side(other.id) != -1
            else:
                permitted = True
            if permitted:
                other.send(data+bytes([peer.id]), True)

    def packet(self, p, msg):
        op, n, now = msg[:1], msg[-1], time.monotonic()
        if msg == b"X":
            p.active = False
            return False
        if op == b"U" and 1 < len(msg) <= 25:
            nick = msg[1:].decode("utf8")
            if not nick.isprintable() or "|" in nick or nick.startswith("EPOST") or nick.isascii() and nick.isdigit():
                return False
            p.nick = msg[1:]
        elif op == b"V" and len(msg) == 321:
            if not p.muted:
                self.voice(p, msg, now)
        elif op == b"T" and len(msg) == 2 and (n in (0, 3) if p.id in WATCHERS else n in (0, 1, 2, 5)):
            p.route = n
        elif op == b"Z" and len(msg) == 7:
            area, x, y, role = struct.unpack("<BHHB", msg[1:])
            if p.id not in WORLD or area > 106 or x >= 1280 or y >= 720 or role >= self.core.cast:
                return False
            if not self.phase and (not area or now-p.pos_at >= .032):
                p.pos, p.pos_at = msg[1:], now
        elif p.id in WATCHERS:
            return msg == b"W"
        elif op == b"I" and self.ladder and len(msg) == 33 and not self.phase:
            identity = self.ladder.enroll(msg[1:])
            if not identity or any(other is not p and other.identity == identity for other in self.peers.values()):
                p.send(b"i0")
            else:
                p.identity = identity
                p.send(b"i1")
        elif op == b"B" and len(msg) == 10:
            if self.args.acht:
                return False
            self.core.lib.epc_vote(p.id, *struct.unpack("<iiB", msg[1:]))
        elif op == b"K" and len(msg) in (2,4,8):
            n = msg[1]
            if n > 127 or n & 3 == 3 or len(msg)==4 and not self.args.acht:
                return False
            if len(msg)==8 and self.args.acht:
                return False
            if len(msg)>2 and not self.phase:
                return True
            p.input_at = now
            if n != 1:
                p.activity = now
            p.latest = n
            if len(msg)==4 and self.core.lib.epc_mass_rewind(MASS.index(p.id),int.from_bytes(msg[2:],"little"),n):
                n &= ~28
            if len(msg)==8 and self.core.lib.epc_rewind(p.id,*struct.unpack("<Hi",msg[2:]),n):
                n &= ~28
            if not self.args.acht:
                p.keys = n | (p.keys & 28)
            elif n & 28 or not p.keys & 28:
                p.keys = n
        elif msg == b"q\x08" and p.combat:
            p.keys = p.latest = 1
            if self.args.acht and p.id in MASS:
                self.core.lib.epc_mass_cancel(MASS.index(p.id))
            elif not self.args.acht:
                self.core.lib.epc_cancel(p.id)
        elif len(msg) != 2:
            return False
        elif op == b"Q" and not n:
            p.combat = True
            p.send(msg)
        elif op == b"Q" and p.seq == n:
            value = max(1, min(65535, round((now-p.sent)*1000)))
            p.jitter = (p.jitter*3 + abs(value-p.ping))//4 if p.ping else 0
            p.ping = value
        elif op == b"C" and n < self.core.cast:
            if not self.phase:
                p.hero, p.ready = n, False
                self.place(p)
        elif op == b"A" and n <= 1:
            p.ready = bool(n)
        elif op == b"M" and n <= self.core.arenas:
            p.vote = n
        elif op != b"Q":
            return False
        return True

    async def accept(self, reader, writer):
        peer = Peer(writer)
        peer.ip = writer.get_extra_info("peername")[0]
        self.pending += 1
        try:
            if self.pending > 36:
                return
            while True:
                async with asyncio.timeout(10):
                    size, = struct.unpack("<H", await reader.readexactly(2))
                    if not 1 <= size <= 321:
                        break
                    data = await reader.readexactly(size)
                if not (self.connect(peer, data) if peer.id < 0 else self.packet(peer, data)):
                    break
        except (OSError, EOFError, TimeoutError, UnicodeError):
            pass
        finally:
            self.pending -= 1
            if self.peers.get(peer.id) is peer:
                del self.peers[peer.id]
                if not self.args.acht and peer.id in PLAYERS:
                    self.core.lib.epc_seat(peer.id, -1, -1)
                if peer.active and (self.phase or peer.id in WATCHERS):
                    self.claims[peer.token] = time.monotonic()+20, peer
            writer.close()

    def status(self, now, afk):
        aux = b"D" + bytes([self.args.tribuene, 1, 0, bool(self.suffix)]) + sized(self.tag.encode())
        roster = b"L"+bytes([self.public, self.args.bereit, sum(i in WATCHERS for i in self.peers)])
        for i in range(32):
            p = self.peers.get(i)
            if i < 4:
                roster += (struct.pack("<BBH", p.ready, p.vote, p.ping) if p else bytes([int(i == 0), 0, 0, 0]))
            group = int(self.groups[MASS.index(i)]) if i in MASS else 0
            aux += sized(p.nick if p else b"Server" if not i else b"")
            aux += struct.pack("<BBH", group, bool(afk & (1<<i)), p.jitter if p else 0)
            if i < 4:
                aux += bytes([{"-": 0, "A": 1, "B": 2}[self.teams[i]]])
        aux += self.core.bracket()
        for p in self.peers.values():
            p.send(roster)
            p.send(aux)
            if self.ladder:
                p.send(self.ladder.packet())
            if p.id in self.players and now-p.sent >= 1.2:
                p.seq, p.sent = p.seq % 255 + 1, now
                p.send(b"Q"+bytes([p.seq]))
        if self.udp and (not self.phase or self.args.nachruecken):
            advert = b"EP14"+bytes([self.args.modus, self.args.arena, len(self.players)-sum(i in self.players for i in self.peers)])
            advert += self.tag.encode() + bytes([bool(self.suffix), self.args.region, int(self.args.acht)+(2 if self.phase else 0)])
            if self.args.verzeichnis:
                self.udp.sendto(advert, (str(self.args.verzeichnis), LISTING))
            if self.args.lan:
                self.udp.sendto(advert, ("255.255.255.255", 47932))

    def large_packet(self, afk, extended=False):
        data = bytearray(b"J"+bytes((1, bool(self.phase), 0, 1, self.args.modus, self.args.arena, self.args.nachruecken)))
        for j, i in enumerate(MASS):
            p = self.peers.get(i)
            data.extend((bool(p),self.heroes[j],bool(afk & (1<<i)),"-AB".index(self.teams[j])))
            if j >= 4:
                data.extend(sized(p.nick if p else b""))
                data.extend(struct.pack("<BHH", int(self.groups[j]), p.ping if p else 0, p.jitter if p else 0))
        if self.phase:
            export = self.core.lib.epc_mass_view_ex if extended else self.core.lib.epc_mass_view
            size = export(self.core.buf, LIMIT)
            if not size:
                raise RuntimeError("Fehlendes Netzbild im Großkampf")
            data.extend(self.core.buf.raw[:size])
        return bytes(data)

    def step(self, now):
        if now>=self.next_rules:
            self.reload_rules()
            self.next_rules = now+2
        self.claims = {token: claim for token, claim in self.claims.items() if claim[0] > now}
        active = [p for p in self.peers.values() if p.id in self.players]
        afk = 0
        if not self.phase:
            if now-self.last_pos >= .065:
                self.last_pos = now
                world = [bytes(6)]*len(WORLD)
                for peer in self.peers.values():
                    if peer.active and peer.id in WORLD and now-peer.pos_at < 1.1:
                        world[WORLD.index(peer.id)] = peer.pos
                visible = any(point[0] for point in world)
                if visible or self.world_shown:
                    for peer in self.peers.values():
                        peer.send(b"Z"+b"".join(world))
                self.world_shown = visible
            if len(active) >= self.args.minimum and (not self.args.bereit or all(p.ready for p in active)):
                self.ready_at = self.ready_at or now
                if now-self.ready_at >= self.args.wartezeit:
                    votes = [p.vote for p in active if p.vote]
                    if votes:
                        best = max(votes.count(v) for v in votes)
                        winners = {v for v in votes if votes.count(v)==best}
                        if len(winners)==1:
                            self.args.arena = winners.pop()-1
                            self.core.lobby(self.args)
                            for p in active:
                                self.place(p)
                    for p in active:
                        p.activity = now
                    if self.args.acht:
                        mask = sum(1<<p.id for p in active)
                        seats = sum(1<<MASS.index(p.id) for p in active)
                        sides = VECTOR(*("-AB".index(ch)-1 for ch in self.teams))
                        if not self.core.lib.epc_mass_begin(VECTOR(*self.heroes),sides,seats):
                            raise RuntimeError("Ungültige Regeln für acht Plätze")
                    else:
                        if not self.core.lib.epc_prepare(self.args.turnier, self.args.nachruecken):
                            raise RuntimeError("Fehler bei der Turniervorbereitung")
                        self.core.lib.epc_begin(secrets.randbits(31))
                        mask = self.core.lib.epc_controllers(1)
                    self.entrants = {p.id: (p.identity, p.nick) for p in active if p.identity and mask & (1<<p.id)}
                    self.phase = 1
            else:
                self.ready_at = 0
        elif self.phase == 3:
            self.result_at = self.result_at or now
            if now-self.result_at >= 7:
                self.core.lobby(self.args)
                self.ready_at = self.result_at = self.phase = 0
                self.claims.clear()
                for p in active:
                    p.ready = False
                    p.vote = 0
                    self.place(p)
        else:
            keys = [1]*(8 if self.args.acht else 3)
            for p in active:
                grace = min(.24, .1+(p.jitter*2+p.ping/4)/1000)
                if now-p.input_at < .25+grace:
                    # The next seven local bits carry the last individual packet for
                    # short hold gaps. They never come directly from the wire.
                    keys[MASS.index(p.id) if self.args.acht else p.id-1] = p.keys | (p.latest << 7 if now-p.input_at < grace else 0)
                p.keys &= ~28
                if now-p.activity > 45:
                    afk |= 1<<p.id
            if self.args.acht:
                mask = sum(1<<MASS.index(p.id) for p in active if not afk&(1<<p.id))
                winners = self.core.lib.epc_mass_step(VECTOR(*keys),mask)
                if winners:
                    self.phase = 3
                    if self.ladder:
                        champs = {entry[0] for i,entry in self.entrants.items() if winners & (1<<MASS.index(i))}
                        self.ladder.finish(dict(self.entrants.values()), champs, winners == 255)
            else:
                afk &= self.core.lib.epc_controllers(1)
                self.phase = self.core.lib.epc_step(*keys, afk)
                if self.phase == 3 and self.ladder:
                    winner = self.core.lib.epc_winner()
                    champion = self.entrants.get(winner, ("", b""))[0]
                    self.ladder.finish(dict(self.entrants.values()), champion, winner == -1)
            if not active and not self.claims:
                self.phase = 3
                self.result_at = now-7
        status = now-self.last_status >= .35
        if status:
            self.last_status = now
            self.status(now, afk)
        if self.phase or status:
            image = self.large_packet(afk) if self.args.acht else None
            full = self.large_packet(afk, True) if self.args.acht else None
            for p in self.peers.values():
                p.send((full if p.id in MASS and p.combat else image) or self.core.snapshot(p.id, p.combat), True)

    async def run(self):
        if self.public:
            self.udp, _ = await asyncio.get_running_loop().create_datagram_endpoint(
                asyncio.DatagramProtocol, local_addr=("0.0.0.0", 0), allow_broadcast=self.args.lan)
        try:
            due = time.monotonic()
            while True:
                self.step(time.monotonic())
                due = max(due+1/60, time.monotonic())
                await asyncio.sleep(max(0, due-time.monotonic()))
        finally:
            if self.udp:
                self.udp.close()
            for peer in list(self.peers.values()):
                peer.send(b"!")
                peer.writer.close()


def options():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--bind", type=ipaddress.IPv4Address, default="127.0.0.1")
    p.add_argument("--adresse", type=ipaddress.IPv4Address)
    p.add_argument("--einladung", type=Path, default=Path("Einladung.txt"))
    p.add_argument("--passwort", type=Path)
    p.add_argument("--verzeichnis", type=ipaddress.IPv4Address)
    p.add_argument("--lan", action="store_true")
    p.add_argument("--bereit", action="store_true")
    p.add_argument("--tribuene", action="store_true")
    p.add_argument("--teams", default="---")
    p.add_argument("--gruppen", default="000")
    p.add_argument("--region", type=int, choices=range(7), default=0)
    p.add_argument("--nachruecken", action="store_true")
    p.add_argument("--turnier", type=int, choices=(4, 8, 16, 32, 64), default=0)
    p.add_argument("--acht", action="store_true")
    p.add_argument("--zuschauer", type=int, choices=range(25), default=24)
    p.add_argument("--moderation", type=Path)
    p.add_argument("--rangliste", type=Path)
    p.add_argument("--welt", type=Path, action="append", help="Weitere betreute Saisondatei für die Weltrangliste")
    p.add_argument("--saison", default=time.strftime("%Y-%m"))
    p.add_argument("--modus", type=int, default=0)
    p.add_argument("--arena", type=int, default=0)
    p.add_argument("--leben", type=int, default=3)
    p.add_argument("--sekunden", type=int, default=90)
    p.add_argument("--ki", type=int, default=1)
    p.add_argument("--minimum", type=int, choices=range(1,9), default=1)
    p.add_argument("--wartezeit", type=int, choices=range(2, 121), default=12, metavar="2-120")
    p.add_argument("--kern", type=Path, default=HERE / NAME)
    p.add_argument("--openssl", default="openssl")
    return p


async def serve(args, ready=None):
    size = 8 if args.acht else 3
    if len(args.teams)>size or set(args.teams)-set("AB-") or len(args.gruppen)>size or set(args.gruppen)-set("0123"):
        raise ValueError("Teams aus AB- und Gruppennummern aus 0123 angeben.")
    address = args.adresse or args.bind
    if not int(address):
        raise ValueError("Bitte mit --adresse die erreichbare IPv4 angeben.")
    room = Room(args)
    with tempfile.TemporaryDirectory() as folder:
        ctx, pin = context(*certificate(Path(folder), args.openssl))
    server = await asyncio.start_server(room.accept, str(args.bind), PORT, ssl=ctx, ssl_handshake_timeout=6)
    async with server:
        write_invite(args.einladung, f"EPOST14|{address}|47931|{room.code}|{pin}")
        try:
            if ready is not None:
                ready(room)
            else:
                print("Spielserver bereit. Einladung privat teilen. Strg+C beendet den Server.", flush=True)
            await room.run()
        finally:
            args.einladung.unlink(missing_ok=True)


if __name__ == "__main__":
    try:
        asyncio.run(serve(options().parse_args()))
    except KeyboardInterrupt:
        pass
    except (ValueError, OSError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Start fehlgeschlagen. {err}") from err
