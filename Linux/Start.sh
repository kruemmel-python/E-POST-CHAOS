#!/usr/bin/env bash
set -eu
cd -- "$(dirname -- "$0")"
if [[ $(uname -m) != x86_64 ]]; then echo "E-POST CHAOS requires Linux x86_64." >&2; exit 1; fi
runner=$(command -v wine64 || command -v wine || true)
if [[ -z "$runner" && -x /usr/lib/wine/wine64 ]]; then runner=/usr/lib/wine/wine64; fi
if [[ -z "$runner" ]]; then echo "Install Wine with 64-bit support first." >&2; exit 1; fi
export WINEPREFIX="${EPOST_WINEPREFIX:-${XDG_DATA_HOME:-$HOME/.local/share}/epost-chaos/wine64}"
mkdir -p -- "$(dirname -- "$WINEPREFIX")"
exec "$runner" ./EPostChaos.exe "$@"
