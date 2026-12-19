"""Paired independent confirmation of Rita vs Torsten on the existing game matrix."""
from pathlib import Path
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import argparse
import csv
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument("folder", type=Path)
parser.add_argument("--seed", type=int, default=1060001)
parser.add_argument("--count", type=int, default=100)
parser.add_argument("--workers", type=int, choices=range(1,5), default=2)
parser.add_argument("--auswerten", action="store_true")
args = parser.parse_args()
root = args.folder.resolve()
exe = root / "matrix.exe"
if not 1 <= args.count <= 500 or not 1 <= args.seed <= 2000000000 or not exe.is_file():
    raise ValueError("matrix.exe, Startwert und Umfang prüfen")
out = root / f"Direkt-{args.seed}-{args.count}"
out.mkdir(exist_ok=True)
groups = ("duels", "clean")

def run(group):
    jobs = [f"{group} {seed} {stage} {level} 0 {a} {b} -1 -1 0 0"
            for seed in range(args.seed, args.seed + args.count)
            for level in range(15) for stage in range(6) for a,b in [(1,5),(5,1)]]
    plan, output = out/(group+".txt"), out/(group+".csv")
    if args.auswerten:
        if plan.read_text(encoding="ascii").splitlines()!=jobs:
            raise ValueError(f"{group} Aufträge")
    else:
        plan.write_text("\n".join(jobs)+"\n", encoding="ascii")
        subprocess.run([exe, plan, output],check=True,cwd=out)
    with output.open(encoding="ascii") as f:
        rows=list(csv.DictReader(f))
    counts = Counter()
    diffs = Counter()
    for expected,row in zip(jobs,rows,strict=True):
        actual=" ".join(row[k] for k in "series seed arena level mission a b c d group rotation".split())
        if (actual!=expected or row["realArena"]!=row["arena"] or row["realRule"]!="0"
            or row["timeout"]!="0" or row["startHp0"]!="3" or row["startHp1"]!="3"
            or row["frequency"]!=str(int(group=="duels")) or row["chaos"]!=row["frequency"]
            or row["w"] not in ["0","1","-1"]):
            raise ValueError((expected,row))
        role=0 if row["w"]=="-1" else int(row["ab"[int(row["w"])]])
        counts[role]+=1
        diffs[int(row["seed"])]+=int(role==5)-int(role==1)
    return counts,diffs

def paired(diffs):
    dist=Counter({0:1})
    for delta in diffs.values():
        nxt=Counter()
        for d,n in dist.items():
            nxt[d+delta]+=n
            nxt[d-delta]+=n
        dist=nxt
    return sum(n for d,n in dist.items() if abs(d)>=abs(sum(diffs.values())))/sum(dist.values())

with ThreadPoolExecutor(max_workers=args.workers) as pool:
    result=dict(zip(groups,pool.map(run,groups)))
raw={g:paired(result[g][1]) for g in groups}
total=result["duels"][0]+result["clean"][0]
both={k:result["duels"][1][k]+result["clean"][1][k] for k in result["duels"][1]}
result["Gesamt"]=total,both
adjusted={}
lowest=0
for index,g in enumerate(sorted(groups,key=raw.get)):
    lowest=min(1.,max(lowest,raw[g]*(len(groups)-index)))
    adjusted[g]=lowest
with (out/"Regeln.csv").open("w",newline="",encoding="utf-8") as file:
    writer=csv.writer(file)
    writer.writerow(["Serie","Rita","Torsten","Remis","p_gepaart","p_Holm"])
    for group,(counts,diffs) in result.items():
        row=[group,counts[5],counts[1],counts[0],paired(diffs),adjusted.get(group,"")]
        writer.writerow(row)
        print(*row)

# Exploratory comparison across AI levels. Retain the same seed clusters and
# combine the two rule sets before correcting for the 15 level comparisons.
by_level = [Counter() for _ in range(15)]
by_seed = [Counter() for _ in range(15)]
for group in groups:
    with (out / (group + ".csv")).open(encoding="ascii") as infile:
        for row in csv.DictReader(infile):
            role = 0 if row["w"] == "-1" else int(row["ab"[int(row["w"])]])
            d = int(row["level"])
            by_level[d][role] += 1
            by_seed[d][int(row["seed"])] += int(role == 5) - int(role == 1)
level_p = {i: paired(margins) for i, margins in enumerate(by_seed)}
level_holm = {}
previous = 0.
for n, d in enumerate(sorted(level_p, key=level_p.get)):
    previous = min(1., max(previous, level_p[d] * (len(level_p) - n)))
    level_holm[d] = previous
with (out / "Stufen.csv").open("w", newline="", encoding="utf-8") as file:
    writer = csv.writer(file)
    writer.writerow(["Stufe", "Rita", "Torsten", "Remis", "p_gepaart", "p_Holm"])
    for d, counts in enumerate(by_level):
        if len(by_seed[d]) != args.count or sum(counts.values()) != 24 * args.count:
            raise ValueError(f"Stufe {d}: falsche Anzahl")
        writer.writerow([d, counts[5], counts[1], counts[0], level_p[d], level_holm[d]])
