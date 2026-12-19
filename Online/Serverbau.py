"""Build the native authoritative 60 Hz simulation for Server.py."""
import argparse
import os
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]
NAME = "EPostServer.dll" if os.name == "nt" else "libepostserver.so"


def build(compiler, output):
    output.mkdir(exist_ok=True, parents=True)
    target = output / NAME
    flags = ["-std=c++20", "-O2", "-fvisibility=hidden", "-Wall", "-Wextra", "-Werror",
             "-shared", "-static-libstdc++", "-static-libgcc", "-s"]
    if os.name == "nt":
        flags += ["-static"]
    else:
        flags += ["-fPIC"]
    subprocess.run([compiler, *flags, "-I", str(ROOT), str(ROOT / "Online" / "Serverkern.cpp"),
                    "-o", str(target)], check=True)
    print(target)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--compiler", default="g++")
    p.add_argument("--ausgabe", type=Path, default=ROOT / "Online")
    args = p.parse_args()
    build(args.compiler, args.ausgabe)
