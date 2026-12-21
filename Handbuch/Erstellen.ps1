param(
    [string]$KR = 'H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
    [string]$Python = 'python',
    [switch]$NurBilder,
    [string[]]$Sprachen = @('de-DE'),
    [switch]$Alle
)
# After Bauen.ps1, with ReportLab and pypdf installed in the given interpreter.
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$work = Join-Path $root 'tmp\pdfs'
$binary = Join-Path $work 'illustrate.exe'
$locales = 'de-DE en-GB en-US fr-FR es-ES it-IT pt-PT pt-BR nl-NL pl-PL cs-CZ tr-TR uk-UA ru-RU sv-SE da-DK ja-JP zh-CN ko-KR ar-SA'.Split(' ')
if ($Alle) { $Sprachen=$locales }
foreach ($language in $Sprachen) {
    if ($locales -cnotcontains $language) { throw "Unbekannte Sprache $language" }
    if ($language -ne 'de-DE') {
        if (!(Test-Path -LiteralPath "$root/Sprachen/$language.txt")) { throw "Spielkatalog $language fehlt" }
        if (!$NurBilder -and !(Test-Path -LiteralPath "$root/Sprachen/$language.json")) { throw "Handbuchkatalog $language fehlt" }
    }
}
$previousLocale=$env:EPOST_MANUAL_LOCALE
New-Item -ItemType Directory -Force -Path (Join-Path $work 'art') | Out-Null
$oldPath = $env:PATH
Push-Location $root
try {
    $env:PATH = "$KR\toolchain\bin;$env:PATH"
    & "$KR\toolchain\bin\g++.exe" -std=c++20 -Wall -Wextra -Werror "-I$root" "-I$root\KR_BUILD" "-I$KR\toolchain\include" Handbuch/illustrate.cpp KR_BUILD/rust_module/target/release/libkr_rust.a "-L$KR\toolchain\lib" -lSDL3 -lgdi32 -luser32 -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -lwinmm -lws2_32 -luserenv -lbcrypt -lntdll -o $binary
    if ($LASTEXITCODE) { throw 'Bildgenerator konnte nicht gebaut werden.' }
    Copy-Item "$root/KR_BUILD/EPostTatarus.dll" -Destination $work -Force
    if (Test-Path "$root/Sprachen") {
        New-Item -ItemType Directory -Force "$work/Sprachen" | Out-Null
        Get-ChildItem "$root/Sprachen" -Filter '*.txt' -File | Copy-Item -Destination "$work/Sprachen" -Force
    }
    $version = (Select-String -Path EPostChaos.krproject -Pattern '^version = "([^"]+)"').Matches[0].Groups[1].Value
    foreach ($language in $Sprachen) {
        $env:EPOST_MANUAL_LOCALE=$language
        $dir=$work
        $output="$root/output/pdf"
        $suffix=''
        if ($language -ne 'de-DE') {
            $dir=Join-Path $work $language
            $output=Join-Path $output $language
            $suffix="/Handbuch/$language"
        }
        New-Item -ItemType Directory -Force "$dir/art" | Out-Null
        $process = Start-Process -FilePath $binary -WorkingDirectory $dir -PassThru -Wait -WindowStyle Hidden
        if ($process.ExitCode) { throw "Illustrationen $language fehlgeschlagen ($($process.ExitCode))" }
        if ($NurBilder) { continue }
        & $Python Handbuch/manual.py --locale $language
        if ($LASTEXITCODE) { throw "Handbuch $language konnte nicht erstellt werden." }
        & $Python Handbuch/pruefen.py "$output/Spielanleitung.pdf"
        if ($LASTEXITCODE) { throw "Handbuchprüfung $language fehlgeschlagen." }
        foreach ($target in @($root, "$root/KR_BUILD", "$root/EPostChaos-$version")) {
            if (Test-Path -LiteralPath $target -PathType Container) {
                if ($suffix) { New-Item -ItemType Directory -Force "$target$suffix" | Out-Null }
                Copy-Item -LiteralPath "$output/Spielanleitung.pdf","$output/Spielanleitung.txt" -Destination "$target$suffix"
            }
        }
    }
} finally {
    $env:EPOST_MANUAL_LOCALE=$previousLocale
    $env:PATH = $oldPath
    Pop-Location
}
