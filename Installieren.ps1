# Optional im entpackten Paket. Keine Administratorrechte erforderlich.
param(
    [string]$Ziel = (Join-Path $env:LOCALAPPDATA 'Programs\EPostChaos\2.1.0'),
    [switch]$OhneVerknuepfung,
    [switch]$Entfernen,
    [string]$Sprache = (Get-UICulture).Name,
    [switch]$Sprachdaten
)
$ErrorActionPreference='Stop'
$locales=Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $PSScriptRoot 'Sprachen/Setup.json') | ConvertFrom-Json
$names=@($locales.PSObject.Properties.Name)
$Sprache=$Sprache.Replace('_','-')
if($Sprache -notin $names){
    $prefix=$Sprache.Split('-')[0]
    $Sprache=$names | Where-Object { $_.Split('-')[0] -eq $prefix } | Select-Object -First 1
    if(!$Sprache){$Sprache='en-GB'}
}
$msg=$locales.$Sprache
if($Sprachdaten){return [pscustomobject]@{Locale=$Sprache;Messages=$msg}}
$files=@('KRVN.dll','docs/Internetraum.md','docs/Broker.md','Sprachen/Setup.json','Lokalisierung/i18Token/LICENSE','docs/Online210.html','docs/DauerWM210.md','docs/Freitag210.md','docs/TV200.md','docs/Donnerstag200.md','docs/Sprachen180.md','docs/Mittwoch170.md','docs/Stadt170.md','docs/Kampf170.md','docs/Wirtschaft170.md','docs/Control170.md',
    'assets/Buero0.pcm','assets/Buero1.pcm','assets/Buero2.pcm','assets/Buero3.pcm','assets/Buero4.pcm','assets/Buero-Lizenzen.md',
    'docs/Bau160.md','docs/Vorstand160.md','docs/Wirtschaft160.md','docs/Personal160.md','docs/Konzern160.md','Online/Vorstand.py','Online/Vorstandtest.py','Installieren.ps1','EPostChaos.exe','SDL3.dll','EPostTLS.dll','EPostTatarus.dll','TATARUS-Quellen.zip','libiconv-2.dll',
    'Spielanleitung.pdf','Spielanleitung.txt','OpenSSL-Lizenz.txt','SDL3-Lizenz.txt','libiconv-Lizenz.txt',
    'Online\Relay.py','Online\Relaytest.py','docs\Mehrspieler.md','docs\Modi100.md','docs\Figuren100.md',
    'docs\images\schichtplan.png','docs\images\headset.png','Mods\Nachtschalter.epmod','docs\Mods.md','docs\Modi110.md','docs\Figuren110.md','Online\Verzeichnis.py','Online\Server.py','Online\Saison.py','docs\Modi120.md','docs\Figuren120.md','docs\Studio120.md','docs/images/modi140-montag.png','docs/images/modi140-kaffee.png','docs/images/modi140-dark-ralf.png','docs/Modi140.md','docs/Figuren140.md','docs/images/figuren140.png','docs/images/drbug140.png','docs/images/merge140.png','docs/Netzabnahme140.md','docs/Leben140.md','docs/images/leben140.png','docs/Modi130.md','docs/Figuren130.md','docs/Studio130.md','docs/images/modi130-arbeitstag.png','docs/images/modi130-kuendigungsroyale.png','docs/images/modi130-pokal64.png','docs/images/modi130-projekt-nachtschicht.png','assets/Orchester.epc','assets/Orchester.json','Setup.ps1','Online\Servertest.py','Online\Serverbau.py','Online/Serverkern.cpp','Online/Serververwaltung.py','Musikimport.ps1','docs/Leben150.md','docs/Control151.md','docs/Modi150.md','docs/Figuren150.md','docs/Netzabnahme150.md')
if(Test-Path -LiteralPath (Join-Path $PSScriptRoot 'KRVN-Broker.txt') -PathType Leaf){$files+='KRVN-Broker.txt'}
foreach($name in $names){
    if($name -cnotmatch '^[a-z]{2}-[A-Z]{2}$'){throw $msg.BadPath}
    foreach($relative in "Sprachen/$name.txt","Sprachen/$name.json","Handbuch/$name/Spielanleitung.pdf","Handbuch/$name/Spielanleitung.txt"){
        if(Test-Path -LiteralPath (Join-Path $PSScriptRoot $relative) -PathType Leaf){$files+=$relative}
    }
}
foreach($scriptFile in Get-ChildItem -LiteralPath (Join-Path $PSScriptRoot 'Online') -Filter '*.py' -File -ErrorAction SilentlyContinue){
    $relative='Online/'+$scriptFile.Name
    if($relative -notin ($files -replace '\\','/')){$files+=$relative}
}
foreach($lib in 'Online\EPostServer.dll','Online\libepostserver.so'){
    if(Test-Path -LiteralPath (Join-Path $PSScriptRoot $lib)){$files+=$lib}
}
$manifest=Join-Path $Ziel 'Installationsliste.json'
function Assert-EPostSetupPath([string]$ItemPath){
    while($ItemPath){
        if((Test-Path -LiteralPath $ItemPath) -and ((Get-Item -LiteralPath $ItemPath -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)){
            throw "$($msg.BadPath) $ItemPath"
        }
        $ItemPath=Split-Path -Parent $ItemPath
    }
}
Assert-EPostSetupPath $manifest
$programs=[Environment]::GetFolderPath('Programs')
$link=if($programs){ Join-Path $programs 'E-POST CHAOS 2.1.0.lnk' }
if(!$link -and !$Entfernen -and !$OhneVerknuepfung){
    Write-Warning $msg.NoMenu
}
if($Entfernen){
    if(-not (Test-Path -LiteralPath $manifest -PathType Leaf)){throw $msg.NoManifest}
    $installed=Get-Content -Raw -LiteralPath $manifest | ConvertFrom-Json
    if($installed.Version -ne '2.1.0'){throw $msg.WrongVersion}
    $root=(Resolve-Path -LiteralPath $Ziel).Path
    if(($root -ne (Resolve-Path -LiteralPath $PSScriptRoot).Path)){throw $msg.RunInFolder}
    foreach($relative in $files){
        $dest=Join-Path $root $relative
        if(-not (Test-Path -LiteralPath $dest -PathType Leaf)){continue}
        $dir=Split-Path -Parent $dest
        while($dir -ne $root){
            if(!$dir -or ((Get-Item -LiteralPath $dir).Attributes -band [IO.FileAttributes]::ReparsePoint)){throw $msg.BadPath}
            $dir=Split-Path -Parent $dir
        }
        if($installed.Files.$relative -eq (Get-FileHash -LiteralPath $dest).Hash){
            Remove-Item -LiteralPath $dest
        }else{Write-Warning "$($msg.Keep) $relative"}
    }
    if($link -and $installed.Link -and (Test-Path -LiteralPath $link) -and (Get-FileHash -LiteralPath $link).Hash -eq $installed.Link){Remove-Item -LiteralPath $link}
    Remove-Item -LiteralPath $manifest
    Write-Output $msg.Removed
    return
}
$bank=Get-Content -Raw -Encoding UTF8 -LiteralPath (Join-Path $PSScriptRoot 'assets/Orchester.json') | ConvertFrom-Json
if($bank.samples.Count -ne 55 -or $bank.sha256 -ne (Get-FileHash -LiteralPath (Join-Path $PSScriptRoot 'assets/Orchester.epc')).Hash){throw $msg.Bank}
$created=@{}
$previous=$null
if(Test-Path -LiteralPath $manifest){
    $previous=Get-Content -Raw -LiteralPath $manifest | ConvertFrom-Json
    if($previous.Version -ne '2.1.0' -or !$previous.Files -or !$previous.Files.PSObject.Properties.Count){throw $msg.Existing}
    foreach($item in $previous.Files.PSObject.Properties){$created[$item.Name]=$item.Value}
}
foreach($relative in $files){
    $source=Join-Path $PSScriptRoot $relative
    if(-not (Test-Path -LiteralPath $source -PathType Leaf)){throw "$($msg.Missing) $relative"}
    $dest=Join-Path $Ziel $relative
    Assert-EPostSetupPath $dest
    if((Test-Path -LiteralPath $dest) -and (Get-FileHash -LiteralPath $dest).Hash -ne (Get-FileHash -LiteralPath $source).Hash){
        throw "$($msg.Conflict) $dest"
    }
}
foreach($relative in $files){
    $source=Join-Path $PSScriptRoot $relative
    $dest=Join-Path $Ziel $relative
    if(-not (Test-Path -LiteralPath $dest)){
        New-Item -Path (Split-Path -Parent $dest) -ItemType Directory -Force | Out-Null
        [IO.File]::Copy($source,$ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($dest),$false)
        $created[$relative]=(Get-FileHash -LiteralPath $source).Hash
    }
    if((Get-FileHash -LiteralPath $dest).Hash -ne (Get-FileHash -LiteralPath $source).Hash){throw "$($msg.Copy) $relative"}
}
$shortcutHash=$previous.Link
if($link -and -not $OhneVerknuepfung -and -not (Test-Path -LiteralPath $link)){
    $shortcut=(New-Object -ComObject WScript.Shell).CreateShortcut($link)
    $shortcut.TargetPath=(Join-Path $Ziel 'EPostChaos.exe')
    $shortcut.WorkingDirectory=$Ziel
    $shortcut.Save()
    $shortcutHash=(Get-FileHash -LiteralPath $link).Hash
}
@{Version='2.1.0';Files=$created;Link=$shortcutHash} | ConvertTo-Json | Set-Content -Encoding utf8 -LiteralPath $manifest
Write-Output "E-POST CHAOS 2.1.0 • $($msg.Installed) $Ziel"
