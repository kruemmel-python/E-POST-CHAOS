"""Paired chaos duels on all arenas, plus a byte-for-byte repeat of the complete run."""
import argparse
import csv
import itertools
import statistics
import subprocess
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

parser = argparse.ArgumentParser()
parser.add_argument("folder", type=Path)
parser.add_argument("--workers", type=int, default=4, choices=range(1, 13))
args = parser.parse_args()
root = args.folder.resolve()
exe = root / "matrix.exe"
subprocess.run([exe], cwd=root, check=True)
out = root / "Chaos120"
out.mkdir(exist_ok=True)
roles, arenas, levels = 48, 41, 15
duels = []
for i, (a, b) in enumerate(itertools.combinations(range(roles), 2)):
    for s in range(arenas):
        seed = 120000 + s * 2048 + i
        for first, second in [(a, b), (b, a)]:
            duels.append((seed, s, (i+s) % levels, first, second, i))

def batch(key):
    suffix, start = key
    job = out / f"{suffix}{start:06}.jobs"
    job.write_text("".join(f"chaos100 {seed} {stage} {level} 0 {a} {b} -1 -1 {group} 0\n"
                           for seed, stage, level, a, b, group in duels[start:start+size]), encoding="ascii")
    subprocess.run([exe, job, job.with_suffix(".csv")], cwd=root, check=True)
    print("Fertig", job.stem, flush=True)

size = 2048
starts = range(0, len(duels), size)
with ThreadPoolExecutor(max_workers=args.workers) as pool:
    list(pool.map(batch, itertools.product("AB", starts)))
frames, faults = [], []
wins, first_events, level_counts = Counter(), Counter(), Counter()
for start in starts:
    path = out / f"A{start:06}.csv"
    if path.read_bytes() != (out / f"B{start:06}.csv").read_bytes():
        raise RuntimeError(f"Abweichung bei Wiederholung {start}")
    with path.open(newline="") as src:
        for i, row in enumerate(csv.DictReader(src)):
            actual = tuple(int(row[x]) for x in ("seed", "arena", "level", "a", "b", "group"))
            if (actual != duels[start+i] or row["arena"] != row["realArena"] or row["w"] not in ["0","1","-1"]
                    or row["timeout"] != "0" or row["realRule"] != "0" or row["chaos"] != "1"
                    or row["frequency"] != "1" or row["visible"] != row["expected"]):
                faults.append(row)
            frames.append(int(row["f"]))
            level_counts[int(row["level"])] += 1
            wins[row["w"]] += 1
            if int(row["kind"]) >= 0:
                first_events[int(row["kind"])] += 1
if len(frames) != len(duels) or set(level_counts) != set(range(levels)):
    raise ValueError(f"{len(frames)} von {len(duels)} Resultaten, Stufen {level_counts}")
print(f"{len(frames)} Duelle, identische Wiederholung, {len(faults)} Fehler, Median {statistics.median(frames)} Frames")
print(f"Siege P1 {wins['0']}, P2 {wins['1']}, Remis {wins['-1']}. Verschiedene erste Ereignisse {len(first_events)}")
print("Duelle pro Stufe", sorted(level_counts.items()))
for row in faults[:5]:
    print(row)
if faults:
    raise SystemExit(1)
