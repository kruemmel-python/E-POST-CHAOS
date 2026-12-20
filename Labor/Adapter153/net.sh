#!/bin/bash
set -euo pipefail
base=$(realpath "$1")
cd "$(dirname "$(realpath "$0")")"
mkdir -p binE/logs
python3 -B "$base/Online/Serverbau.py" --ausgabe binE
python3 -B "$base/Online/Servertest.py" --kern "$PWD/binE/libepostserver.so" > binE/logs/Server.txt
python3 -B "$base/Online/Relaytest.py" > binE/logs/Relay.txt
