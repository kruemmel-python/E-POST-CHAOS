param([string]$TestsDir=(Join-Path $PSScriptRoot "Tests"),[string]$Exe=(Join-Path $PSScriptRoot 'EPostChaos.exe'))
$ErrorActionPreference='Stop'
$exe=(Resolve-Path -LiteralPath $Exe).Path
$dir=Join-Path $TestsDir ('Netz-'+[guid]::NewGuid().ToString('N'))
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
if (!$ok -or !($report -match '3 Gaeste und Figurenwahl OK') -or !($report -match 'TLS 1.3')) { throw 'Netzwerktest fehlgeschlagen' }
$report | Set-Content -Path (Join-Path $TestsDir 'Netztest.txt') -Encoding UTF8

function Wait-EPostPeer($proc,[string]$name) {
    if (!$proc.WaitForExit(45000) -or $proc.ExitCode -ne 0) {throw "$name gescheitert, Code $($proc.ExitCode) in $dir"}
}
function Wait-EPostSignal([string]$file) {
    foreach ($n in 1..625) {
        if(Test-Path (Join-Path $dir $file)){return}
        Start-Sleep -Milliseconds 40
    }
    throw "Kein Signal $file"
}
try {
    Wait-EPostPeer (Start-EPostTestPeer Campus) Campus
    $proof=Start-EPostTestPeer Pruefhost
    Wait-EPostSignal Aktuell.tmp
    foreach ($job in 'Alt','Identitaet','Manuell'){
        Wait-EPostPeer (Start-EPostTestPeer $job) $job
    }
    Start-Sleep -Milliseconds 100
    $seat=Start-EPostTestPeer Platz
    Wait-EPostSignal Besetzt.tmp
    Wait-EPostPeer (Start-EPostTestPeer Voll) Voll
    New-Item "$dir/Weiter.tmp" -ItemType File | Out-Null
    Wait-EPostPeer $seat Platz
    Start-Sleep -Milliseconds 150
    New-Item "$dir/Messen.tmp" -ItemType File | Out-Null
    Wait-EPostPeer (Start-EPostTestPeer Messung) Messung
    New-Item "$dir/Ende.tmp" -ItemType File | Out-Null
    Wait-EPostPeer $proof Pruefhost
    $room=Start-EPostTestPeer Raumhost
    Wait-EPostSignal Raum8.tmp
    $clients=foreach ($job in 'Spieler','TribuneA','TribuneB') {Start-EPostTestPeer $job}
    foreach($participant in $clients){Wait-EPostPeer $participant Raumgast}
    Wait-EPostPeer $room Raumhost
    Wait-EPostPeer (Start-EPostTestPeer Studio) Studio
    $initial=Start-EPostTestPeer TauschHost
    Wait-EPostSignal Tausch.tmp
    $replacement=Start-EPostTestPeer TauschA
    $follower=Start-EPostTestPeer TauschB
    Wait-EPostPeer $initial TauschHost
    Wait-EPostPeer $replacement TauschA
    Wait-EPostPeer $follower TauschB
    foreach($size in 4,8){
        $prefix=if($size -eq 8){'Acht'}else{'Vier'}
        $leader=Start-EPostTestPeer ($prefix+'0')
        Wait-EPostSignal ($prefix+'Start.tmp')
        $crew=foreach($n in 1..($size-2)){Start-EPostTestPeer ($prefix+$n)}
        if($size -eq 8){
            $crew+=@(foreach($n in 1..24){Start-EPostTestPeer ("Rang"+$n)})
        }
        Wait-EPostSignal ($prefix+'Eintritt.tmp')
        $late=Start-EPostTestPeer ($prefix+($size-1))
        Wait-EPostPeer $leader ($prefix+'Host')
        foreach($participant in $crew){Wait-EPostPeer $participant ($prefix+'Gast')}
        Wait-EPostPeer $late ($prefix+'Eintritt')
    }
    Get-ChildItem "$dir/Netz-*.txt" | ForEach-Object { $_.Name; Get-Content $_ } | Set-Content "$TestsDir/Netztest.txt" -Encoding UTF8
    Get-Content "$TestsDir/Netztest.txt"
} finally {
    foreach ($file in 'Vorher.tmp','Aktuell.tmp','Raum8.tmp','Tausch.tmp','VierStart.tmp','AchtStart.tmp'){
        $path=Join-Path $dir $file
        if(Test-Path -LiteralPath $path){Remove-Item -LiteralPath $path}
    }
}
