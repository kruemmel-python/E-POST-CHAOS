#!/usr/bin/env bash
# Bash / WSL, from a source tree including Labor, Online and Tatarus.
set -euo pipefail
export LC_ALL=C.UTF-8
src=$(realpath "$(dirname "$0")/..")
a=$(realpath "${1:?Auftrag}")
w=$(realpath -m "${2:?Neues Ziel}")
test ! -e "$w" || exit 2
mkdir -p "$w"
exec > >(tee "$w/lauf.log") 2>&1
trap 'echo "Ende $(date -u +%FT%TZ) Status $?"' EXIT
date -u;g++ --version;python3 --version
python3 -c 'assert __debug__;import sys;sys.exit(int(not __debug__))'
ref="$a/Referenz_1.5.2"
(cd "$ref";sha256sum --quiet -c SHA256SUMS.txt)
cp -r "$ref" "$w/Referenzkopie"
bash "$w/Referenzkopie/Pruefstand/auswerten.sh"
bash "$a/Kernprobe.sh" "$src" "$w/FinalK" kandidat
mkdir "$w/F";cd "$w/F"
cp "$ref"/Pruefstand/*.{hpp,cpp,py,sh} .
cp "$src/Labor/Adapter153/"{moral.py,duelle.py,net.sh} .
bash life.sh "$src"
bash sdk.sh "$src"
bash experiment.sh "$src"
bash net.sh "$src"
python3 moral.py "$src"
bash compile.sh "$src" "$src" E matrix figuren150 modi150 modi150Matrix modi150Aktionen modi150Effekte sonder profiltest sozial derby sportprobe eigene
python3 duelle.py 4 E
python3 duelle.py 4 Kontrolle E
for tool in Grenzen Kontrolle Derby Reichweite Buehnen Kontakte;do
 g++ -std=c++20 -Wall -Wextra -Werror -I"$src" -O2 "$src/Labor/${tool}153.cpp" -o "$tool"
done
./Kontakte > "$w/Kontakte153.txt"
./Buehnen > "$w/Buehnen.csv"
./Reichweite > "$w/Reichweite.csv"
./Derby > "$w/Derby153.csv"
./Grenzen > "$w/Grenzen.txt"
./Kontrolle > "$w/KontrolleE.csv"
sed 's/925000/1025000/' "$src/Labor/Kontrolle153.cpp" >fresh.cpp
g++ -std=c++20 -Wall -Wextra -Werror -I"$src" -O2 fresh.cpp -o fresh
./fresh > "$w/Frisch.csv"
python3 "$src/Labor/Bilanz153.py" "$w"
