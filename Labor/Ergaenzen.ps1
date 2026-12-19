#requires -Version 7.0
param([Parameter(Mandatory)][string]$Ziel,[string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',[string]$Python='python')
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$Ziel=(New-Item -ItemType Directory -Path $Ziel).FullName
$work=(New-Item -ItemType Directory -Path "$root/tmp/Profil-$([guid]::NewGuid().ToString('N'))").FullName
$pathBefore=$env:PATH
Push-Location $root
try {
    $Python=(Get-Command $Python).Source
    ./Labor/Kern.ps1 -KR $KR -Out $work -Job neustart
    Push-Location $work
    try {
        & "$work/neustart.exe" schreiben > "$Ziel/Neustart.log"
        if($LASTEXITCODE){throw "Profil schreiben $LASTEXITCODE"}
        $hash=(Get-FileHash Probe.txt).Hash
        & "$work/neustart.exe" lesen >> "$Ziel/Neustart.log"
        if($LASTEXITCODE -or (Get-FileHash Probe.txt).Hash -ne $hash){throw "Profil laden $LASTEXITCODE"}
        "Profil unverändert $hash" >> "$Ziel/Neustart.log"
    }finally{Pop-Location}
    & $Python Labor/verzoegerung.py "$root/EPostChaos.exe" "$Ziel/Verzoegerung" *> "$Ziel/Verzoegerung.log"
    if($LASTEXITCODE){throw "Verzögerungsprobe $LASTEXITCODE"}
    Get-FileHash EPostChaos.exe,EPostTLS.dll,libiconv-2.dll,SDL3.dll | Format-List > "$Ziel/Dateien.txt"
}finally{Pop-Location;$env:PATH=$pathBefore}
