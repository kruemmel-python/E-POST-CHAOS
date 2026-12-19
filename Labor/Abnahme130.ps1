#requires -Version 7.0
param(
    [string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
    [string]$OpenSSL='C:\msys64\mingw64',[string]$Python='python',
    [string]$Ausgabe="$PSScriptRoot/../Ergebnis",
    [Parameter(Mandatory)][string]$ServerBin,[switch]$Balance,[switch]$Vermittlung
)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$target=(New-Item -ItemType Directory -Force -Path (Join-Path $Ausgabe ('130-'+[guid]::NewGuid().ToString('N')))).FullName
$ServerBin=(Resolve-Path $ServerBin).Path
$before=$env:PATH
Write-Output "Abnahme in $target"
Push-Location $target
try{
    $env:PATH="$KR/toolchain/bin;$before"
    & "$root/Bauen.ps1" -KR $KR -OpenSSL $OpenSSL -TestsDir "$target/Spiel" -Test -ServerBin $ServerBin
    Copy-Item "$PSScriptRoot/Profil090.txt" "$target/Stempelpass.txt"
    foreach($task in 'spielwelt100','modi100','modiUI','modi110','modi110UI','modi120','modi120Aktionen','modi120Matrix','modi120Nacht','modi120UI','modi130','modi130Aktionen','modi130Matrix','modi130UI','figuren130','figuren120','figuren110','figurenprobe','schicht','atelierprobe','kernzeit','zentrale100','matrix'){
        & "$PSScriptRoot/Kern.ps1" -Root $root -Out $target -KR $KR -Job $task
        if($task -eq 'matrix'){
            & $Python "$PSScriptRoot/matrix130.py" $target *> "$target/matrix.log"
        }else{
            & "$target/$task.exe" *> "$target/$task.log"
        }
        if($LASTEXITCODE){throw "Prüfung $task fehlgeschlagen ($LASTEXITCODE)"}
        Get-Content "$target/$task.log" -Tail 1
    }
    $office=(New-Item -ItemType Directory -Force "$target/Betrieb").FullName
    Copy-Item "$PSScriptRoot/Alt100/*.txt" -Destination $office
    Copy-Item "$PSScriptRoot/Alt120" -Destination "$office/Alt120" -Recurse
    Copy-Item "$root/Mods" -Destination "$office/Mods" -Recurse
    & "$PSScriptRoot/Kern.ps1" -Root $root -Out $office -KR $KR -Job betrieb110
    Push-Location $office
    try {
        & "$office/betrieb110.exe" *> "$office/Betrieb.log"
        if($LASTEXITCODE){throw 'Betriebsprüfung'}
    }finally{Pop-Location}
    $studio=(New-Item -ItemType Directory -Force "$target/Studio").FullName
    Copy-Item "$PSScriptRoot/Alt110/*.txt" -Destination $studio
    & "$PSScriptRoot/Kern.ps1" -Root $root -Out $studio -KR $KR -Job studio130
    Push-Location $studio
    try {
        & "$studio/studio130.exe" *> "$studio/Studio.log"
        if($LASTEXITCODE){throw 'Studioprüfung'}
    }finally{Pop-Location}
    & $Python "$PSScriptRoot/musikbank.py"
    if($LASTEXITCODE){throw 'Aufnahmen'}
    & "$KR/toolchain/bin/g++.exe" -std=c++20 -Wall -Wextra -Werror -O2 "$PSScriptRoot/musik130.cpp" -o "$target/musik.exe"
    if($LASTEXITCODE){throw 'Sampler-Build'}
    & "$target/musik.exe" "$root/assets/Orchester.epc" > "$target/Musik.csv"
    if($LASTEXITCODE){throw 'Sampler'}
    & "$PSScriptRoot/Portabel.ps1" -Run $target
    $exe="$root/EPostChaos-1.3.0/EPostChaos.exe"
    if($Vermittlung){
        & $Python "$root/Online/Relaytest.py" --spiel $exe
        if($LASTEXITCODE){throw 'Relay'}
    }
    foreach($delay in 0,40,80,150,81){
        $extra=if($delay -eq 81){@(80,'jitter')}else{@($delay)}
        & $Python "$PSScriptRoot/verzoegerung.py" $exe "$target/RTT$delay" @extra
        if($LASTEXITCODE){throw "Netzprobe $delay"}
    }
    if($Balance){& "$PSScriptRoot/Figuren130.ps1" -KR $KR -Ausgabe $target -Balance -Python $Python -Seed 2278000}
    & "$PSScriptRoot/Praxis.ps1" -KR $KR -Root $root -Dest "$target/Praxis"
    foreach($script in 'bildzeit','takt'){
        & $Python "$PSScriptRoot/$script.py" "$target/Praxis"
        if($LASTEXITCODE){throw "Bildmessung $script"}
    }
    Get-FileHash "$target/EPostChaos-1.3.0-Windows-x64.zip"
}finally{
    Pop-Location
    $env:PATH=$before
}
