#requires -Version 7.0
param([Parameter(Mandatory)][string]$Spiel,[Parameter(Mandatory)][string]$Ziel,[ValidateRange(10,86400)][int]$Sekunden=14400)
$ErrorActionPreference='Stop'
$Ziel=(New-Item -ItemType Directory -Path $Ziel).FullName
$exe=(Resolve-Path "$Spiel/EPostChaos.exe").Path
$previous=@{}
foreach($key in 'APPDATA','EPOST_TEST','EPOST_NET_TEST','EPOST_WINDOW_TEST','EPOST_LANGTEST'){
    $previous[$key]=[Environment]::GetEnvironmentVariable($key)
    Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue
}
try{
    $env:APPDATA=$Ziel
    $env:EPOST_LANGTEST="$Sekunden"
    (Get-FileHash $exe).Hash > "$Ziel/Build.txt"
    $start=Get-Date
    $p=Start-Process -FilePath $exe -WorkingDirectory $Ziel -WindowStyle Hidden -PassThru
    'UTC,seconds,workingSet,privateBytes,handles,cpu' > "$Ziel/Prozess.csv"
    while(!$p.WaitForExit(5000)){
        $p.Refresh()
        $now=Get-Date
        "$($now.ToUniversalTime().ToString('o')),$([int]($now-$start).TotalSeconds),$($p.WorkingSet64),$($p.PrivateMemorySize64),$($p.HandleCount),$([int]$p.CPU)" >> "$Ziel/Prozess.csv"
        if(($now-$start).TotalSeconds -gt 40 -and (!(Test-Path "$Ziel/Dauer.csv") -or ($now-(Get-Item "$Ziel/Dauer.csv").LastWriteTime).TotalSeconds -gt 30)){
            throw '30 Sekunden ohne Lebenszeichen'
        }
        if(($now-$start).TotalSeconds -gt ($Sekunden+90)){throw 'Zeitlimit'}
    }
    if($p.ExitCode){throw "Dauerlauf beendet mit $($p.ExitCode)"}
    $rows=Import-Csv "$Ziel/Dauer.csv"
    if([long]$rows[-1].ms -lt 1000*$Sekunden){throw 'Laufzeit nicht erreicht'}
    $rows[-1]
    if($Sekunden -ge 14400){
        if(($rows.rule|Sort-Object -Unique).Count -lt 9 -or ($rows.stage|Sort-Object -Unique).Count -lt 7){throw 'Rotation unvollständig'}
        $samples=Import-Csv "$Ziel/Prozess.csv"
        foreach($metric in 'handles','privateBytes'){
            $first=($samples[120..359] |Measure-Object -Property $metric -Average).Average
            $last=($samples[-240..-1] |Measure-Object -Property $metric -Average).Average
            if($last-$first -gt $(if($metric -eq 'handles'){50}else{67108864})){throw "Ressourcenwachstum $metric untersuchen"}
        }
    }
}finally{
    if($p -and !$p.HasExited){$p.Kill();$p.WaitForExit()}
    foreach($key in $previous.Keys){if($null -eq $previous[$key]){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}else{[Environment]::SetEnvironmentVariable($key,$previous[$key])}}
}