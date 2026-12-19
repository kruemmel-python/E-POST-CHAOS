"""Verify the shipped recordings against their individual credits and checksums."""
import hashlib
import json
from pathlib import Path
import struct

assets = Path(__file__).resolve().parents[1] / "assets"
bank = (assets / "Orchester.epc").read_bytes()
meta = json.loads((assets / "Orchester.json").read_text(encoding="utf-8"))
if hashlib.sha256(bank).hexdigest() != meta["sha256"]:
    raise ValueError("Prüfsumme der Musikbank")
magic, count = struct.unpack_from("<8sI", bank)
if magic != b"EPCPCM13" or count != 55 or count != len(meta["samples"]):
    raise ValueError("Kopf der Musikbank")
offset = 12
instruments = {}
for index, sample in enumerate(meta["samples"]):
    instrument, note, length = struct.unpack_from("<III", bank, offset)
    offset += 12
    data = bank[offset:offset+2*length]
    offset += 2*length
    if not length or len(data) != 2*length or hashlib.sha256(data).hexdigest() != sample["pcm"]:
        raise ValueError(f"PCM {index}")
    if sample["note"] != note or instruments.setdefault(instrument, sample["instrument"]) != sample["instrument"]:
        raise ValueError(f"Instrument {index}")
    if not sample["url"].startswith("https://") or "CC0" not in sample["license"] or not sample["credit"]:
        raise ValueError(f"Quellenangabe {index}")
if offset != len(bank):
    raise ValueError("Dateiende")
print(f"{count} Aufnahmen aus {len(instruments)} Instrumentgruppen geprüft")
