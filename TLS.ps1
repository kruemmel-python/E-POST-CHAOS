param([string]$OpenSSL='C:\msys64\mingw64',[string]$Output="$PSScriptRoot\KR_BUILD")
$ErrorActionPreference='Stop'
$env:PATH="$OpenSSL\bin;$env:PATH"
New-Item -ItemType Directory -Force $Output | Out-Null
& "$OpenSSL/bin/g++.exe" -std=c++20 -O2 -Wall -Wextra -Werror -shared -static -s "$PSScriptRoot/tls.cpp" -o "$Output/EPostTLS.dll" -lssl -lcrypto -lws2_32 -lcrypt32 -lbcrypt -ladvapi32 -luser32 -lwinhttp
if ($LASTEXITCODE) {throw 'OpenSSL-Anbindung nicht gebaut'}
Copy-Item "$OpenSSL/share/licenses/openssl/LICENSE" "$Output/OpenSSL-Lizenz.txt"
