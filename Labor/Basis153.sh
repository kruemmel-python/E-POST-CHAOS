#!/usr/bin/env bash
# Checkout with the 1.5.2 commit, WSL or Linux.
set -euo pipefail
a=$(realpath "${1:?Auftrag}")
w=$(realpath -m "${2:?Neues Ziel}")
test ! -e "$w" || exit 2
mkdir -p "$w/A" "$w/Vergleich"
ref=$a/Referenz_1.5.2
(cd "$ref";sha256sum --quiet -c SHA256SUMS.txt)
git archive c291bfb96bc8c2c0a81eb47e4f52e8bc5add7a33 -- '*.hpp' '*.cpp' Online Labor EPostChaos.krproject | tar -x -C "$w/A"
cp "$ref/Pruefstand/"*.{py,cpp,hpp,sh} "$w/Vergleich/"
for v in B C D;do
 cp -r "$w/A" "$w/$v"
 case "$v" in B) patches=("$ref/Kontakte.patch");; C) patches=("$ref/Sport.patch");; D) patches=("$ref/Kontakte.patch" "$ref/Sport.patch");; esac
 (cd "$w/$v";git apply --check "${patches[@]}";git apply "${patches[@]}")
done
bash "$a/Kernprobe.sh" "$w/D" "$w/ProbeD" kombiniert
cd "$w/Vergleich"
for v in A B C D;do
 bash compile.sh "$w/$v" "$w/$v" "$v" matrix
 python3 duelle.py 4 "$v"
done
