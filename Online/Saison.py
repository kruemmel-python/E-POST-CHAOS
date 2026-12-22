"""One authoritative season ledger per dedicated server. No client score imports."""
import hashlib
import hmac
import json
import os
from pathlib import Path
import secrets
import struct
import tempfile


def small(data):
    return bytes([len(data)]) + data


class Ledger:
    def __init__(self, path, season):
        self.path = Path(path)
        key = self.path.with_name(self.path.name + ".key")
        if not season or not season.isascii() or not season.replace("-", "").replace("_", "").isalnum() or len(season)>20:
            raise ValueError("Saisonname aus bis zu 20 Buchstaben, Ziffern, Minus oder Unterstrich angeben.")
        self.season = season
        self.data = {}
        if self.path.is_file():
            self.key = key.read_bytes()
            if len(self.key) != 32 or self.path.stat().st_size > 8_000_000:
                raise ValueError("Saisondaten oder Schlüssel ungültig.")
            mac, data = self.path.read_bytes().split(b"\n", 1)
            if not hmac.compare_digest(mac, self.auth(data)):
                raise ValueError("Saisondatei verändert oder Schlüssel falsch. Start abgebrochen.")
            self.data = json.loads(data)
        else:
            self.key = secrets.token_bytes(32)
            with os.fdopen(os.open(key, os.O_CREAT | os.O_EXCL | os.O_WRONLY, 0o600), "wb") as stream:
                stream.write(self.key)
            self.save()

    def auth(self, data):
        return hmac.digest(self.key, data, "sha256").hex().encode()

    def save(self):
        raw = json.dumps(self.data, separators=(",", ":"), sort_keys=True).encode()
        if len(raw) > 8_000_000:
            raise ValueError("Saisondatei voll.")
        with tempfile.NamedTemporaryFile(dir=self.path.parent, delete=False) as out:
            out.write(self.auth(raw) + b"\n" + raw)
            out.flush()
            os.fsync(out.fileno())
        os.replace(out.name, self.path)

    def enroll(self, secret):
        # A caller may generate another profile, but cannot take over a ranked
        # identity without its secret. Store only a digest on the server.
        if len(secret) != 32 or any(v not in b"0123456789abcdef" for v in secret):
            return ""
        return hashlib.sha256(secret).hexdigest()

    def finish(self, participants, winner, tied=False):
        winners = winner if isinstance(winner, set) else {winner}
        if len(set(participants)) < 2 or (not winners.intersection(participants) and not tied):
            return
        rows = self.data.setdefault(self.season, {})
        for identity, nick in participants.items():
            current = rows.setdefault(identity, [nick.decode(), 0, 0, 0])
            current[0] = nick.decode()
            current[1] += 1
            if tied:
                current[3] += 1
            elif identity in winners:
                current[2] += 1
                current[3] += 3
        self.save()

    def federate(self, regions):
        # Only administrator-provided, authenticated season files. The host
        # refreshes snapshots on change, without ever creating a missing file.
        paths = {Path(p).resolve() for p in regions}
        if self.path.resolve() in paths or len(paths) != len(regions) or len(paths) > 12:
            raise ValueError("Region doppelt oder zu viele Regionen.")
        self.regions = {}
        for path in sorted(paths):
            if not path.is_file():
                raise FileNotFoundError(path)
            stamp = path.stat().st_mtime_ns
            self.regions[path] = stamp, Ledger(path, self.season)
        self.refresh_at = 0

    def combined(self):
        import time
        sources = []
        current = time.monotonic()
        if current >= getattr(self, "refresh_at", 0):
            for path, (stamp, last) in getattr(self, "regions", {}).items():
                try:
                    changed = path.stat().st_mtime_ns
                    if changed != stamp:
                        self.regions[path] = changed, Ledger(path, self.season)
                except (ValueError, OSError):
                    # An interrupted regional transfer cannot displace a valid snapshot.
                    continue
            self.refresh_at = current + 5
        sources.extend(ledger for _, ledger in getattr(self, "regions", {}).values())
        rows = {}
        for ledger in [*sources, self]:
            for identity, (nick, games, wins, points) in ledger.data.get(self.season, {}).items():
                row = rows.setdefault(identity, [nick, 0, 0, 0])
                row[0] = nick
                for index, value in enumerate((games, wins, points), 1):
                    row[index] = min(100000000, row[index] + value)
        return rows

    def packet(self):
        rows = self.combined() if getattr(self, "regions", {}) else self.data.get(self.season, {})
        best = sorted(rows.values(), key=lambda row: (-row[3], -row[2], row[1], row[0]))[:8]
        return b"O" + small(self.season.encode()) + bytes([len(best)]) + b"".join(
            small(nick.encode()) + struct.pack("<iii", games, wins, points)
            for nick, games, wins, points in best)
