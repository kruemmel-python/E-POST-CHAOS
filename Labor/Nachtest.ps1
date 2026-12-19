#requires -Version 7.0
param([Parameter(Mandatory)][string]$Run,[string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',[string]$Python='python')
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$Run=(Resolve-Path $Run).Path
$work=(New-Item -ItemType Directory -Path "$root/tmp/Gegenprobe-$([guid]::NewGuid().ToString('N'))").FullName
$pathBefore=$env:PATH
Push-Location $root
try {
    $Python=(Get-Command $Python).Source
    ./Labor/Kern.ps1 -KR $KR -Out $work -Job weste
    & "$work/weste.exe" > "$Run/Weste.csv" 2> "$Run/Weste.log"
    if($LASTEXITCODE -or (Import-Csv "$Run/Weste.csv").Count -ne 21){throw 'Warnwestenprobe fehlgeschlagen'}
    ./Labor/Kern.ps1 -KR $KR -Out $work -Job tief
    ./Labor/Kern.ps1 -KR $KR -Out $work -Job gegenprobe
    & $Python Labor/gegenprobe.py $work $Run *> "$Run/Gegenprobe.log"
    if($LASTEXITCODE){throw "Nachtest fehlgeschlagen ($LASTEXITCODE)"}
}finally{Pop-Location;$env:PATH=$pathBefore}
