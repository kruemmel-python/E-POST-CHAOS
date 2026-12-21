#!/bin/sh
set -eu
bin=$(cd "$1" && pwd)
shift
if [ "${1:-}" = --selftest ]; then
  exec python3 "$(dirname "$0")/../tests/smoke.py" "$bin"
fi
exec "$bin/KrvnBroker" "$@"

