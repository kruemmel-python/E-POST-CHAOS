#requires -Version 7.0
param([Parameter(Mandatory)][string]$KR,[Parameter(Mandatory)][string]$Ziel,
      [Parameter(Mandatory)][string]$ServerBin,[string]$Python='python',[int]$Dauer=0)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
if(Test-Path -LiteralPath $Ziel){throw 'Neues Ziel erforderlich'}
$Ziel=(New-Item -ItemType Directory $Ziel).FullName
$before=$env:APPDATA
$pathBefore=$env:PATH
try {
    $env:APPDATA=(New-Item -ItemType Directory "$Ziel/Profil").FullName
    $env:PATH="$KR/toolchain/bin;$pathBefore"
    & "$root/Bauen.ps1" -KR $KR -Test -ServerBin $ServerBin -TestsDir "$Ziel/FinalTest" *> "$Ziel/finalbuild.log"
    & "$root/Handbuch/Erstellen.ps1" -KR $KR -Python $Python *> "$Ziel/manual.log"
    foreach($task in 'matrix','schicht','control151','moral151','modi150UI','Manager153','studio150'){
        $dest="$Ziel/$task"
        & "$PSScriptRoot/Kern.ps1" -Root $root -Out $dest -KR $KR -Job $task
        if($task -eq 'studio150'){Copy-Item "$PSScriptRoot/Alt110/*.txt" $dest}
        Push-Location $dest
        try{
            & "$dest/$task.exe" *> run.log
            if($LASTEXITCODE){throw "$task Exit $LASTEXITCODE"}
        }finally{Pop-Location}
    }
    Copy-Item "$Ziel/matrix/Headless.trace" $Ziel
    & "$PSScriptRoot/Portabel.ps1" -Run $Ziel *> "$Ziel/portabel.log"
    if($Dauer){& "$PSScriptRoot/Dauer.ps1" -Spiel "$root/EPostChaos-1.5.3" -Ziel "$Ziel/Dauer" -Sekunden $Dauer}
}finally{$env:APPDATA=$before;$env:PATH=$pathBefore}
