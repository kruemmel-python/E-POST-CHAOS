param([string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',[string]$Job='konzern160')
$ErrorActionPreference='Stop'
$Root=Split-Path $PSScriptRoot
$Out=New-Item -ItemType Directory -Path "$Root/tmp/$Job-$([guid]::NewGuid().ToString('N'))"
$env:PATH="$KR/toolchain/bin;$env:PATH"
$exe="$Out/$Job.exe"
& "$KR/toolchain/bin/g++.exe" -std=c++20 -Wall -Wextra -Werror -O0 "-I$Root" "-I$Root/KR_BUILD" "-I$KR/toolchain/include" "$PSScriptRoot/$Job.cpp" "$Root/KR_BUILD/rust_module/target/release/libkr_rust.a" "-L$KR/toolchain/lib" -lSDL3 -lgdi32 -luser32 -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -lwinmm -lws2_32 -luserenv -lbcrypt -lntdll -o $exe
if($LASTEXITCODE){throw 'Kompilierung fehlgeschlagen'}
Push-Location $Out
try {
    Write-Output $Out.FullName
    Copy-Item "$Root/KR_BUILD/SDL3.dll" $Out
    if($Job -eq 'konzern160' -and $env:EPOST_PYTHON){
        & $env:EPOST_PYTHON "$PSScriptRoot/Verbund160.py" $exe
    }else{& $exe}
    if($LASTEXITCODE){throw "Prüfung fehlgeschlagen ($LASTEXITCODE)"}
} finally {Pop-Location}
