#requires -Version 7.0
param([Parameter(Mandatory)][string]$Ziel,[string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',[string]$Python='python')
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$Ziel=(New-Item -ItemType Directory -Path $Ziel).FullName
$work=(New-Item -ItemType Directory -Path "$root/tmp/Fest-$([guid]::NewGuid().ToString('N'))").FullName
$pathBefore=$env:PATH
Push-Location $root
try {
    $Python=(Get-Command $Python).Source
    ./Labor/Kern.ps1 -KR $KR -Out $work -Job historisch
    foreach($part in 'A','B'){
        & $Python Labor/lauf.py "$work/historisch.exe" "$Ziel/$part" four *> "$Ziel/$part.log"
        if($LASTEXITCODE){throw "Feste Positionen $part"}
    }
    if((Get-FileHash "$Ziel/A/four.csv").Hash -ne (Get-FileHash "$Ziel/B/four.csv").Hash){throw 'Feste Positionen abweichend'}
}finally{Pop-Location;$env:PATH=$pathBefore}
