"""Cross-check raw nanoseconds against the original tick + render + present series."""
import csv
from pathlib import Path
import statistics
import sys

folder = Path(sys.argv[1])
def read(name):
    with (folder / name).open(encoding="utf-8-sig", newline="") as src:
        return list(csv.DictReader(src))

log = (folder/"Praxis.log").read_text(encoding="utf-8-sig")
if "VSync 1 period_ns " not in log or "OK VSync 1 bis zum letzten Bild" not in log:
    raise ValueError("VSync nicht bestätigt")
frames = read("Bilderzeit.csv")
clock = read("Bildabstand.csv")
if len(frames) != 2160 or len(clock) != 2160:
    raise ValueError("unvollständige Messung")
for j, (f, t) in enumerate(zip(frames, clock, strict=True)):
    if int(t["step"]) != j or int(f["step"]) != j or int(f["voice"]) != int(j >= 780):
        raise ValueError(("Zuordnung", j))
    raw = sum(float(f[k])*1000 for k in ("tick_us","render_us","present_us"))
    active = int(t["active_ns"])
    interval = int(t["interval_ns"])
    if abs(raw-active)>200 or abs(float(f["present_us"])*1000-int(t["present_ns"]))>100:
        raise ValueError(("Messuhren", j, raw, active))
    if interval < active + int(t["pace_ns"]) + int(t["input_ns"]):
        raise ValueError(("Zeitfolge", j))

with (folder/"Takt.csv").open("w", newline="", encoding="utf-8-sig") as out:
    table = csv.writer(out)
    table.writerow(["Messung","N","P50_ms","P95_ms","P99_ms","Maximum_ms","Ueber_1000_60_ms"])
    for key in ["active_ns","present_ns","pace_ns","input_ns","interval_ns"]:
        values = [int(x[key]) for x in clock]
        q = statistics.quantiles(values,n=100,method="inclusive")
        stats = [round(x/1e6,6) for x in (q[49],q[94],q[98],max(values))]
        row = [key,len(values),*stats,sum(x*60>10**9 for x in values)]
        table.writerow(row)
        print(*row)
    print("Present-Rückgaben pro Sekunde",round(len(clock)*1e9/sum(int(x["interval_ns"]) for x in clock),4))
