#requires -Version 7.0
param([Parameter(Mandatory)][string]$Projekt,[Parameter(Mandatory)][string]$Lauf,
      [Parameter(Mandatory)][string]$Ziel,[Parameter(Mandatory)][string]$KR,[string]$Python='python')
$ErrorActionPreference='Stop'
$Ziel=(New-Item -ItemType Directory -Path $Ziel).FullName
$Projekt=(Resolve-Path $Projekt).Path
$Lauf=(Resolve-Path $Lauf).Path
$envBefore=$env:PATH
Push-Location $Ziel
try{
    $env:PATH="$KR/toolchain/bin;$env:PATH"
    foreach($job in 'schicht','neutral090','paarprobe'){
        & "$PSScriptRoot/Kern.ps1" -KR $KR -Root $Projekt -Out "$Ziel/Build" -Job $job
        $output=@{schicht='Schicht.log';neutral090='Neutral.csv';paarprobe='Paarprobe.log'}[$job]
        & "$Ziel/Build/$job.exe" > $output
        if($LASTEXITCODE){throw "Prüfung $job"}
    }
    & $Python "$PSScriptRoot/diagnose090.py" $Ziel
    if($LASTEXITCODE){throw 'Diagnose'}
    & $Python "$PSScriptRoot/gegencheck090.py" $Lauf $KR $Projekt > Mutation.log
    if($LASTEXITCODE){throw 'Negative Kontrollen'}
    & "$PSScriptRoot/Geraete090.ps1" -KR $KR -Root $Projekt -Dest "$Ziel/Geraete"
}finally{Pop-Location;$env:PATH=$envBefore}