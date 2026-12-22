# Windows PowerShell, installation into the current user's Programs directory.
param([switch]$Pruefen,[string]$Sprache=(Get-UICulture).Name)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Windows.Forms
$ziel=Join-Path $env:LOCALAPPDATA 'Programs\EPostChaos\2.0.0'
if($Pruefen){Write-Output $ziel;return}
$caption='E-POST CHAOS 2.0.0'
$installer=Join-Path $PSScriptRoot 'Installieren.ps1'
$data=& $installer -Sprachdaten -Sprache $Sprache
$msg=$data.Messages
function Show-EPostQuestion([string]$Prompt,[string]$Accept,[string]$Reject){
    $window=New-Object System.Windows.Forms.Form
    try {
        $window.Text=$caption
        $window.StartPosition='CenterScreen'
        $window.FormBorderStyle='FixedDialog'
        $window.MaximizeBox=$false
        $window.MinimizeBox=$false
        $window.AutoSize=$true
        $window.AutoSizeMode='GrowAndShrink'
        $window.Font=[System.Drawing.SystemFonts]::MessageBoxFont
        if($data.Locale -eq 'ar-SA'){
            $window.RightToLeft='Yes'
            $window.RightToLeftLayout=$true
        }
        $panel=New-Object System.Windows.Forms.FlowLayoutPanel
        $panel.AutoSize=$true
        $panel.AutoSizeMode='GrowAndShrink'
        $panel.FlowDirection='TopDown'
        $panel.WrapContents=$false
        $panel.Padding=16
        $text=New-Object System.Windows.Forms.Label
        $text.Text=$Prompt
        $text.AutoSize=$true
        $text.UseMnemonic=$false
        $text.MaximumSize=New-Object System.Drawing.Size(490,0)
        $panel.Controls.Add($text)
        $buttons=New-Object System.Windows.Forms.FlowLayoutPanel
        $buttons.AutoSize=$true
        $buttons.WrapContents=$false
        foreach($answer in 'OK','Cancel'){
            $button=New-Object System.Windows.Forms.Button
            $button.AutoSize=$true
            $button.Padding=4
            $button.DialogResult=$answer
            if($answer -eq 'OK'){
                $button.Text=$Accept
                $window.AcceptButton=$button
            }else{
                $button.Text=$Reject
                $window.CancelButton=$button
            }
            $buttons.Controls.Add($button)
        }
        $panel.Controls.Add($buttons)
        $window.Controls.Add($panel)
        return $window.ShowDialog() -eq 'OK'
    }finally{$window.Dispose()}
}
try {
    if(!(Show-EPostQuestion "$($msg.Confirm)`n`n$ziel" $msg.Install $msg.Cancel)){return}
    & $installer -Ziel $ziel -Sprache $data.Locale
    if(Show-EPostQuestion $msg.Launch $msg.Yes $msg.No){
        Start-Process -FilePath (Join-Path $ziel 'EPostChaos.exe') -WorkingDirectory $ziel -WindowStyle Normal
    }
} catch {
    [System.Windows.Forms.MessageBox]::Show("$($msg.Failed)`n`n$($_.Exception.Message)",$caption,'OK','Error') | Out-Null
    throw
}
