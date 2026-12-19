# Windows PowerShell, installation into the current user's Programs directory.
param([switch]$Pruefen)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Windows.Forms
$ziel=Join-Path $env:LOCALAPPDATA 'Programs\EPostChaos\1.4.0'
if($Pruefen){Write-Output $ziel;return}
$caption='E-POST CHAOS 1.4.0'
$dialog=[System.Windows.Forms.MessageBox]
try {
    $msg="Installation und Startmenü-Verknüpfung für dieses Windows-Konto anlegen?`n`n$ziel`n`nFrühere Versionen und Spielstände bleiben erhalten."
    if($dialog::Show($msg,$caption,'OKCancel','Information') -ne 'OK'){return}
    & (Join-Path $PSScriptRoot 'Installieren.ps1') -Ziel $ziel
    if($dialog::Show('Spiel jetzt starten?',$caption,'YesNo','Question') -eq 'Yes'){
        Start-Process -FilePath (Join-Path $ziel 'EPostChaos.exe') -WorkingDirectory $ziel -WindowStyle Normal
    }
} catch {
    $dialog::Show($_.Exception.Message,$caption,'OK','Error') | Out-Null
    throw
}
