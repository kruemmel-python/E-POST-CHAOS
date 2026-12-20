"""Paired simulations using the actual game binary built with Labor/Kern.ps1."""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from itertools import combinations
from pathlib import Path
import argparse
import csv
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("folder", type=Path)
parser.add_argument("--workers", type=int, default=3, choices=range(1, 13))
parser.add_argument("--seed", type=int, default=15000000)
parser.add_argument("--pilot", action="store_true")
parser.add_argument("--reichweite", action="store_true",
                    help="Die vier korrigierten Fernfinales gegen alle 99 Gegner je Stufe prüfen.")
parser.add_argument("--bestaetigen", action="store_true",
                    help="Separate Kontrolle Rita gegen Torsten mit 60 weiteren Startwerten.")
parser.add_argument("--auswerten", action="store_true",
                    help="Vergleicht vorhandene Aufträge und Ergebnisse mit der vollständigen Auftragsliste.")
args = parser.parse_args()
if sum((args.pilot, args.bestaetigen, args.reichweite)) > 1:
    parser.error("Bitte nur eine Prüfreihe auswählen.")
base = args.folder.resolve()
exe = base / "matrix.exe"
if not exe.is_file():
    raise FileNotFoundError(exe)
out = base / ("Reichweite" if args.reichweite else "Bestaetigung" if args.bestaetigen else "Pilot" if args.pilot else "Bilanz")
out.mkdir(exist_ok=True)
roles = range(100)
corrected_roles = (80, 85, 88, 96)
levels = range(20)
series = []
controls = range(17930001, 17930061) if args.bestaetigen else range(17820001, 17820021)
for d in ([] if args.bestaetigen else levels):
    for m in range(1 if args.pilot or args.reichweite else 9):
        lines = []
        for n, (a, b) in enumerate(combinations(roles, 2)):
            if args.reichweite and a not in corrected_roles and b not in corrected_roles:
                continue
            stage = (a * 7 + b * 11 + d) % 6 if args.pilot or args.reichweite else m
            seed = args.seed + 131072 * d + 8192 * m + n
            for first, second in [(a, b), (b, a)]:
                lines.append(f"clean {seed} {stage} {d} 0 {first} {second} -1 -1 0 0")
        series.append((f"Stufe-{d:02}-{m}", lines))
for profile in ([] if args.reichweite else ["duels", "clean"]):
    for d in levels:
        lines = [f"{profile} {seed} {m} {d} 0 {a} {b} -1 -1 0 0"
                 for seed in controls for m in range(6)
                 for a, b in [(1, 5), (5, 1)]]
        series.append((f"Rita-{profile}-{d:02}", lines))

def execute(item):
    name, lines = item
    todo, results = out / (name + ".txt"), out / (name + ".csv")
    if args.auswerten:
        if todo.read_text(encoding="ascii").splitlines() != lines:
            raise ValueError(f"{todo}: Auftragsliste passt nicht zu Startwert und Auswahl.")
    else:
        todo.write_text("\n".join(lines) + "\n", encoding="ascii")
        subprocess.run([exe, todo, results], cwd=out, check=True)
    stats = Counter()
    with results.open(encoding="ascii") as infile:
        rows = csv.DictReader(infile)
        for exp, row in zip(lines, rows, strict=True):
            actual = " ".join(row[key] for key in
                              "series seed arena level mission a b c d group rotation".split())
            if (actual != exp or row["arena"] != row["realArena"] or row["timeout"] != "0"
                    or row["realRule"] != "0" or row["w"] not in ["-1", "0", "1"]
                    or row["startHp0"] != "3" or row["startHp1"] != "3"
                    or row["chaos"] != str(int(row["series"] == "duels"))
                    or row["frequency"] != str(int(row["series"] == "duels"))):
                raise ValueError(f"{name}, Eingabe {exp}, Ergebnis {row}")
            seats = [int(row["a"]), int(row["b"])]
            for seat, role in enumerate(seats):
                category = "Alle" if name.startswith("Stufe") else row["series"]
                d = int(row["level"])
                for level in [d, -1]:
                    stats[category, level, role, "games"] += 1
                    stats[category, level, role, "wins"] += int(row["w"]) == seat
                    stats[category, level, role, "draws"] += row["w"] == "-1"
    return stats

all_stats = Counter()
# Write a few large batches so starting processes never dominates small samples.
batches = []
for family in ("Stufe", "Rita"):
    lines = [line for name, scheduled in series if name.startswith(family) for line in scheduled]
    size = 7800 if args.reichweite else 12000
    for i in range(0, len(lines), size):
        batches.append((f"{family}-{i:06}", lines[i:i+size]))
with ThreadPoolExecutor(args.workers) as pool:
    for values in pool.map(execute, batches):
        all_stats.update(values)
with (out / "Statistik.csv").open("w", newline="", encoding="utf-8") as file:
    writer = csv.writer(file)
    writer.writerow(["Serie", "Stufe", "Rolle", "Spiele", "Siege", "Remis", "Sieganteil"])
    for category in (("Alle",) if args.reichweite else ("duels", "clean") if args.bestaetigen else ("Alle", "duels", "clean")):
        for d in [*levels, -1]:
            rates, ties = [], 0
            for role in (roles if category == "Alle" else [1, 5]):
                games, wins, draws = [all_stats[category, d, role, field]
                                      for field in ("games", "wins", "draws")]
                count = ((len(roles)-1) * (2 if args.pilot else 18)) if category == "Alle" else 12 * len(controls)
                if args.reichweite:
                    count = 2 * (len(roles)-1 if role in corrected_roles else len(corrected_roles))
                if games != count * (len(levels) if d == -1 else 1):
                    raise ValueError((category, d, role, games))
                rate = round(100 * wins / games, 2)
                writer.writerow([category, d, role, games, wins, draws, rate])
                if not args.reichweite or role in corrected_roles:
                    rates.append((rate, role))
                ties += draws
            if category == "Alle":
                print("Stufe", d, "Minimum", min(rates), "Maximum", max(rates), "Remis", ties // 2)
            elif d == -1:
                print(category, "Rita", rates[1], "Torsten", rates[0], "Remis", ties // 2)
print(sum(len(lines) for _, lines in series), "Duelle, alle Eingaben und Ergebnisse geprüft")

def permutation(sample):
    """Two-sided sign flips of the seed-level paired win differences."""
    margin = abs(sum(sample.values()))
    dist = Counter({0: 1})
    for delta in sample.values():
        nxt = Counter()
        for state, count in dist.items():
            nxt[state + delta] += count
            nxt[state - delta] += count
        dist = nxt
    return sum(count for state, count in dist.items() if abs(state) >= margin) / sum(dist.values())

if __name__ == "__main__" and not args.reichweite:
    seeds = {level: Counter() for level in [*levels, -1]}
    for name, _ in batches:
        if not name.startswith("Rita"):
            continue
        with (out / (name + ".csv")).open(encoding="ascii") as file:
            for row in csv.DictReader(file):
                index = int(row["w"])
                hit = 0 if index == -1 else 1 if row["ab"[index]] == "5" else -1
                for d in [int(row["level"]), -1]:
                    seeds[d][row["seed"]] += hit
    raw = {d: permutation(values) for d, values in seeds.items()}
    corrected = {}
    lo = 0.0
    for pos, d in enumerate(sorted(levels, key=raw.get)):
        lo = min(1.0, max(lo, raw[d] * (len(levels) - pos)))
        corrected[d] = lo
    with (out / "RitaVergleich.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(["Stufe", "Rita", "Torsten", "Remis", "p_gepaart", "p_Holm"])
        for d in [*levels, -1]:
            result = [sum(all_stats[s, d, k, field] for s in ("clean", "duels"))
                      for k, field in [(5, "wins"), (1, "wins"), (5, "draws")]]
            writer.writerow([d, *result, raw[d], corrected.get(d, "")])
            print("Rita / Torsten", d, *result, "p", raw[d], "Holm", corrected.get(d, ""))
