#requires -Version 7.0
param([Parameter(Mandatory)][string]$Run)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$run=(New-Item -ItemType Directory -Force $Run).FullName
$cache=(New-Item -ItemType Directory -Path (Join-Path "$root/tmp" ('Entpackt-'+[guid]::NewGuid().ToString('N')))).FullName
$previous=@{}
foreach($key in 'PATH','APPDATA','RUSTFLAGS','EPOST_TEST','EPOST_NET_TEST','EPOST_WINDOW_TEST'){
    $previous[$key]=[Environment]::GetEnvironmentVariable($key)
}
function Start-PortableTest([string]$exe,[string]$where,[string]$key,[string]$flag){
    New-Item -ItemType Directory -Force $where | Out-Null
    [Environment]::SetEnvironmentVariable($key,$flag)
    try{
        $p=Start-Process -FilePath $exe -WorkingDirectory $where -WindowStyle Hidden -PassThru
        if(!$p.WaitForExit(150000)){throw "Zeitlimit $key"}
        "$key Exit $($p.ExitCode)" | Tee-Object "$run/Fenster.log" -Append
        if($p.ExitCode -ne 0){throw "$key fehlgeschlagen"}
    }finally{Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}
}
try{
    $env:APPDATA=$cache
    foreach($key in 'EPOST_TEST','EPOST_NET_TEST','EPOST_WINDOW_TEST'){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}
    $package="$run/EPostChaos-1.6.0-Windows-x64.zip"
    $deliver=@('EPostChaos.exe','libiconv-2.dll','libiconv-Lizenz.txt','EPostTLS.dll','EPostTatarus.dll','TATARUS-Quellen.zip','OpenSSL-Lizenz.txt','SDL3-Lizenz.txt','SDL3.dll','Spielanleitung.pdf','Spielanleitung.txt')
    $deliver+=@('Installieren.ps1','Online/Relay.py','Online/Relaytest.py','docs/Mehrspieler.md','docs/Modi100.md','docs/Figuren100.md','docs/images/schichtplan.png','docs/images/headset.png','Mods/Nachtschalter.epmod','docs/Mods.md','docs/Modi110.md','docs/Figuren110.md','Online/Verzeichnis.py','Online/Server.py','Online/Saison.py','docs/Modi120.md','docs/Figuren120.md','docs/Studio120.md','docs/images/modi140-montag.png','docs/images/modi140-kaffee.png','docs/images/modi140-dark-ralf.png','docs/Modi140.md','docs/Figuren140.md','docs/images/figuren140.png','docs/images/drbug140.png','docs/images/merge140.png','docs/Netzabnahme140.md','docs/Leben140.md','docs/images/leben140.png','docs/Modi130.md','docs/Figuren130.md','docs/Studio130.md','docs/images/modi130-arbeitstag.png','docs/images/modi130-kuendigungsroyale.png','docs/images/modi130-pokal64.png','docs/images/modi130-projekt-nachtschicht.png','assets/Orchester.epc','assets/Orchester.json','Setup.ps1','Online/Servertest.py','Online/Serverbau.py','Online/Serverkern.cpp','Online/Serververwaltung.py','Musikimport.ps1','docs/Leben150.md','docs/Control151.md','docs/Modi150.md','docs/Figuren150.md','docs/Netzabnahme150.md','docs/Bau160.md','docs/Vorstand160.md','docs/Wirtschaft160.md','docs/Personal160.md','docs/Konzern160.md','Online/Vorstand.py','Online/Vorstandtest.py','Online/EPostServer.dll','Online/libepostserver.so')
    $components=$deliver | ForEach-Object {Join-Path "$root/EPostChaos-1.6.0" $_}
    foreach($part in $components){if(!(Test-Path -LiteralPath $part -PathType Leaf)){throw "Fehlende Datei $part"}}
    $components=$deliver | ForEach-Object {($_ -split '/')[0]} | Sort-Object -Unique | ForEach-Object {Join-Path "$root/EPostChaos-1.6.0" $_}
    Compress-Archive -LiteralPath $components -DestinationPath $package
    Expand-Archive $package -DestinationPath "$cache/Portable"
    foreach($file in $deliver){
        if((Get-FileHash "$root/EPostChaos-1.6.0/$file").Hash -ne (Get-FileHash "$cache/Portable/$file").Hash){throw "Paketinhalt $file abweichend"}
    }
    $soundbank="$cache/Portable/assets/Orchester.epc"
    $writer=[System.IO.File]::OpenWrite($soundbank)
    try{$writer.WriteByte(0)}finally{$writer.Dispose()}
    $rejected=$false
    try{& "$cache/Portable/Installieren.ps1" -Ziel "$cache/Testinstallation" -OhneVerknuepfung}
    catch{if($_.Exception.Message -like 'Musikbank*'){$rejected=$true}else{throw}}
    if(!$rejected){throw 'Defekte Musikbank akzeptiert'}
    Copy-Item -LiteralPath "$root/EPostChaos-1.6.0/assets/Orchester.epc" -Destination $soundbank -Force
    & "$cache/Portable/Installieren.ps1" -Ziel "$cache/Testinstallation" -OhneVerknuepfung
    if((Get-FileHash "$cache/Testinstallation/EPostChaos.exe").Hash -ne (Get-FileHash "$cache/Portable/EPostChaos.exe").Hash){throw 'Installation'}
    & "$cache/Portable/Setup.ps1" -Pruefen
    & "$cache/Portable/Installieren.ps1" -Ziel "$cache/Testinstallation" -OhneVerknuepfung
    'Eigener Spielstand' | Set-Content "$cache/Testinstallation/Benutzer.txt"
    'Geänderte Datei' | Add-Content "$cache/Testinstallation/Spielanleitung.txt"
    & "$cache/Testinstallation/Installieren.ps1" -Ziel "$cache/Testinstallation" -Entfernen
    if((Test-Path "$cache/Testinstallation/EPostChaos.exe") -or !(Test-Path "$cache/Testinstallation/Benutzer.txt") -or !(Test-Path "$cache/Testinstallation/Spielanleitung.txt")){throw 'Deinstallation'}
    $env:PATH="$env:SystemRoot\System32;$env:SystemRoot"
    Start-PortableTest "$cache/Portable/EPostChaos.exe" "$run/Portabel" EPOST_TEST 1
    Start-PortableTest "$cache/Portable/EPostChaos.exe" "$run/Portabel" EPOST_WINDOW_TEST 1
    if(!(Test-Path "$run/Portabel/Fensterprofil/TATARUS-150/0/99.epc") -or !(Select-String -Path "$run/Portabel/Lebensprobe.txt" -Pattern '^0 100 [1-9]')){throw 'TATARUS im Paket'}
    if(!(Test-Path "$run/Portabel/Hauptmenue.png") -or !(Test-Path "$run/Portabel/Fenstertest.png") -or !(Test-Path "$run/Portabel/Audiotest.txt")){throw 'Fensterbeleg fehlt'}
    if((Get-Content -Raw -LiteralPath "$run/Portabel/Audiotest.txt").Trim() -ne 'SDL OK'){throw 'SDL-Audioausgabe fehlgeschlagen'}
    & "$root/Netztest.ps1" -Exe "$cache/Portable/EPostChaos.exe" -TestsDir "$run/Portabel/Netz" *> "$run/Portabel/Netz.log"
    if(!(Select-String -Path "$run/Portabel/Netz.log" -Pattern '240 Antworten TLS 1.3')){throw 'Netzbeleg fehlt'}
    if((Get-FileHash "$run/Portabel/Produkt.trace").Hash -ne (Get-FileHash "$run/Headless.trace").Hash){throw 'Portables Paket abweichend'}
    "Portabel geprüft $($deliver.Count) Dateien" | Tee-Object "$run/Fenster.log" -Append
}finally{
    foreach($key in $previous.Keys){if($null -eq $previous[$key]){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}else{[Environment]::SetEnvironmentVariable($key,$previous[$key])}}
}
