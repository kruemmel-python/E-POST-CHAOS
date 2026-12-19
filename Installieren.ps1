# Optional im entpackten Paket. Keine Administratorrechte erforderlich.
param(
    [string]$Ziel = (Join-Path $env:LOCALAPPDATA 'Programs\EPostChaos\1.1.0'),
    [switch]$OhneVerknuepfung
)
$ErrorActionPreference='Stop'
$files=@('EPostChaos.exe','SDL3.dll','EPostTLS.dll','libiconv-2.dll',
    'Spielanleitung.pdf','Spielanleitung.txt','OpenSSL-Lizenz.txt','SDL3-Lizenz.txt','libiconv-Lizenz.txt',
    'Online\Relay.py','Online\Relaytest.py','docs\Mehrspieler.md','docs\Modi100.md','docs\Figuren100.md',
    'docs\images\schichtplan.png','docs\images\headset.png','Mods\Nachtschalter.epmod','docs\Mods.md','docs\Modi110.md','docs\Figuren110.md','Online\Verzeichnis.py','Online\Server.py','Online\Servertest.py','Online\Serverbau.py','Online\Serverkern.cpp')
foreach($lib in 'Online\EPostServer.dll','Online\libepostserver.so'){
    if(Test-Path -LiteralPath (Join-Path $PSScriptRoot $lib)){$files+=$lib}
}
foreach($relative in $files){
    $source=Join-Path $PSScriptRoot $relative
    if(-not (Test-Path -LiteralPath $source -PathType Leaf)){throw "Paket unvollständig. Es fehlt $relative."}
    $dest=Join-Path $Ziel $relative
    if((Test-Path -LiteralPath $dest) -and (Get-FileHash -LiteralPath $dest).Hash -ne (Get-FileHash -LiteralPath $source).Hash){
        throw "Die vorhandene Datei weicht ab. Bitte ein anderes Ziel wählen. $dest"
    }
}
foreach($relative in $files){
    $source=Join-Path $PSScriptRoot $relative
    $dest=Join-Path $Ziel $relative
    if(-not (Test-Path -LiteralPath $dest)){
        New-Item -Path (Split-Path -Parent $dest) -ItemType Directory -Force | Out-Null
        Copy-Item -LiteralPath $source -Destination $dest
    }
    if((Get-FileHash -LiteralPath $dest).Hash -ne (Get-FileHash -LiteralPath $source).Hash){throw "Kopierfehler bei $relative"}
}
if(-not $OhneVerknuepfung){
    $link=Join-Path ([Environment]::GetFolderPath('Programs')) 'E-POST CHAOS 1.1.0.lnk'
    $shortcut=(New-Object -ComObject WScript.Shell).CreateShortcut($link)
    $shortcut.TargetPath=(Join-Path $Ziel 'EPostChaos.exe')
    $shortcut.WorkingDirectory=$Ziel
    $shortcut.Save()
}
Write-Output "E-POST CHAOS 1.1.0 ist installiert in $Ziel."
