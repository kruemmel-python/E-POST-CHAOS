#requires -Version 7.0
param(
    [string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
    [string]$Projekt=(Split-Path -Parent $PSScriptRoot),
    [string]$Ausgabe=(Join-Path ([System.IO.Path]::GetTempPath()) "EPostChaos-Figuren-130"),
    [switch]$Balance,
    [string]$Python="python",
    [ValidateRange(1,12)][int]$Workers=2,
    [ValidateRange(1,1000000000)][int]$Seed=2278000
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath $Projekt).Path
$dir=(New-Item -ItemType Directory -Force -Path (Join-Path $Ausgabe ([guid]::NewGuid().ToString('N')))).FullName
Write-Output $dir
if (!(Test-Path -LiteralPath "$root/KR_BUILD/kr_cpp.cpp")) {throw 'Zuerst Bauen.ps1 ausführen'}
Copy-Item -LiteralPath "$KR/toolchain/bin/SDL3.dll" -Destination $dir
$env:PATH="$KR/toolchain/bin;$env:PATH"
Push-Location $dir
try {
    foreach ($job in 'figurenprobe','figuren110','figuren120','figuren130','schicht','matrix','atelierprobe') {
        & "$PSScriptRoot/Kern.ps1" -KR $KR -Root $root -Out $dir -Job $job
        & "$dir/$job.exe" 2>&1 | Tee-Object -FilePath "$dir/$job.log"
        if ($LASTEXITCODE) {throw "Fehler in $job, Code $LASTEXITCODE"}
    }

    if ($Balance) {
        & $Python -X utf8 "$PSScriptRoot/figuren130.py" $dir --workers $Workers --seed $Seed
        if ($LASTEXITCODE) {throw "Fehler in der Duellmatrix, Code $LASTEXITCODE"}
    }
} finally {
    Pop-Location
}
