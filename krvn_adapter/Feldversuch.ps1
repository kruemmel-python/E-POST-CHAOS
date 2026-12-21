param([Parameter(Mandatory)][string]$Game,[Parameter(Mandatory)][ValidateSet('Host','Gast')][string]$Role,[Parameter(Mandatory)][string]$Broker,[ValidateSet('auto','tcp','direct','relay')][string]$Mode='auto',[string]$CA='')
$ErrorActionPreference='Stop'
if($Broker -notmatch '^(?:[a-zA-Z0-9.-]+|\[[0-9a-fA-F:]+\]):([0-9]{1,5})$' -or [int]$Matches[1] -lt 1 -or [int]$Matches[1] -gt 65535){throw 'Broker mit Port angeben'}
$binary=(Resolve-Path -LiteralPath $Game).Path
$env:EPOST_KRVN_MODE=$Mode
if($CA){$env:EPOST_KRVN_CA=(Resolve-Path -LiteralPath $CA).Path}else{Remove-Item Env:EPOST_KRVN_CA -ErrorAction SilentlyContinue}
if($Role -eq 'Host'){
 Set-Clipboard -Value $Broker
 Write-Output 'Online spielen öffnen, I drücken, Adresse und Richtlinie prüfen, Enter drücken und Einladung mit C kopieren.'
}else{
 Write-Output "Einladung aus vertraulicher Quelle mit Strg+V einfügen. Vor Enter den Broker $Broker und die Richtlinie prüfen."
}
Write-Output 'Für Direktversuche Nur Relay vor der Bestätigung auf beiden Geräten mit R ausschalten. IP-Adressen werden dabei sichtbar.'
Write-Output 'Beitrittszeit, Pfad, Kampf, Sprachverständlichkeit und Wiederbeitritt an beiden Anschlüssen dokumentieren. Keine Einladung in den Bericht aufnehmen.'
Start-Process -FilePath $binary -WorkingDirectory (Split-Path -Parent $binary)
