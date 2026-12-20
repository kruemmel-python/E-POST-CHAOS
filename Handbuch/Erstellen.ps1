param(
    [string]$KR = 'H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
    [string]$Python = 'python',
    [switch]$NurBilder
)
# After Bauen.ps1, with ReportLab and pypdf installed in the given interpreter.
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$work = Join-Path $root 'tmp\pdfs'
$binary = Join-Path $work 'illustrate.exe'
New-Item -ItemType Directory -Force -Path (Join-Path $work 'art') | Out-Null
$oldPath = $env:PATH
Push-Location $root
try {
    $env:PATH = "$KR\toolchain\bin;$env:PATH"
    & "$KR\toolchain\bin\g++.exe" -std=c++20 -Wall -Wextra -Werror "-I$root" "-I$root\KR_BUILD" "-I$KR\toolchain\include" Handbuch/illustrate.cpp KR_BUILD/rust_module/target/release/libkr_rust.a "-L$KR\toolchain\lib" -lSDL3 -lgdi32 -luser32 -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -lwinmm -lws2_32 -luserenv -lbcrypt -lntdll -o $binary
    if ($LASTEXITCODE) { throw 'Bildgenerator konnte nicht gebaut werden.' }
    Copy-Item "$root/KR_BUILD/EPostTatarus.dll" -Destination $work -Force
    $process = Start-Process -FilePath $binary -WorkingDirectory $work -PassThru -Wait -WindowStyle Hidden
    if ($process.ExitCode) { throw 'Illustrationen konnten nicht erstellt werden.' }
    if ($NurBilder) { return }
    & $Python Handbuch/manual.py
    if ($LASTEXITCODE) { throw 'Handbuch konnte nicht erstellt werden.' }
    & $Python Handbuch/pruefen.py
    if ($LASTEXITCODE) { throw 'Handbuchprüfung fehlgeschlagen.' }
    $version = (Select-String -Path EPostChaos.krproject -Pattern '^version = "([^"]+)"').Matches[0].Groups[1].Value
    foreach ($target in @($root, "$root\KR_BUILD", "$root\EPostChaos-$version")) {
        if (Test-Path -LiteralPath $target -PathType Container) {
            Copy-Item -LiteralPath output/pdf/Spielanleitung.pdf,output/pdf/Spielanleitung.txt -Destination $target
        }
    }
} finally {
    $env:PATH = $oldPath
    Pop-Location
}
