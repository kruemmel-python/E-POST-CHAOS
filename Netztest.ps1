$ErrorActionPreference='Stop'
$exe=Join-Path $PSScriptRoot 'EPostChaos.exe'
$dir=Join-Path $PSScriptRoot ('Tests\Netz-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $dir | Out-Null
function Start-EPostTestPeer([string]$JobName) {
    $env:EPOST_NET_TEST=$JobName
    try { Start-Process -FilePath $exe -WorkingDirectory $dir -WindowStyle Hidden -PassThru }
    finally { Remove-Item Env:EPOST_NET_TEST }
}
$hostProcess=Start-EPostTestPeer Host
for ($j=0; $j -lt 100 -and !(Test-Path -LiteralPath (Join-Path $dir 'Raum.tmp')); $j++) { Start-Sleep -Milliseconds 50 }
$reject=Start-EPostTestPeer Abweisung
$null=$reject.WaitForExit(3500)
$processes=@($hostProcess,$reject)
foreach ($id in 1..3) { $processes+=Start-EPostTestPeer "Gast$id" }
$ok=$true
foreach ($proc in $processes) {
    if (!$proc.WaitForExit(21000) -or $proc.ExitCode -ne 0) { $ok=$false }
}
$report=Get-ChildItem -LiteralPath $dir -Filter 'Netz-*.txt' | ForEach-Object { $_.Name; Get-Content -LiteralPath $_.FullName }
$report
$tmp=Join-Path $dir 'Raum.tmp'
if (Test-Path -LiteralPath $tmp) { Remove-Item -LiteralPath $tmp }
if (!$ok) { throw 'Netzwerktest fehlgeschlagen' }
$report | Set-Content -Path (Join-Path $PSScriptRoot 'Tests\Netztest.txt') -Encoding UTF8
