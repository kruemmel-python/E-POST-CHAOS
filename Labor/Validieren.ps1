#requires -Version 7.0
param(
    [string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
    [string]$Pruefstand='',
    [string]$OpenSSL='C:\msys64\mingw64',
    [string]$Python='python',
    [string]$Historie='',
    [int]$Reserve=60000
)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$start=Get-Location
$previous=@{}
foreach($key in 'PATH','APPDATA','RUSTFLAGS','EPOST_TEST','EPOST_NET_TEST','EPOST_WINDOW_TEST'){
    $previous[$key]=[Environment]::GetEnvironmentVariable($key)
}
$run=Join-Path $root ('Ergebnis/Abnahme-'+(Get-Date -Format yyyyMMdd-HHmmss)+'-'+[guid]::NewGuid().ToString('N').Substring(0,5))
$cache=Join-Path $root ('tmp/'+(Split-Path -Leaf $run))
function Confirm-GameExit([string]$step){if($LASTEXITCODE){throw "$step fehlgeschlagen ($LASTEXITCODE)"}}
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
    if($Pruefstand -and !(Test-Path -LiteralPath $Pruefstand)){throw 'Angegebenes Archiv fehlt'}
    if($Pruefstand){$Pruefstand=(Resolve-Path $Pruefstand).Path}
    if($Historie){$Historie=(Resolve-Path $Historie).Path}
    Set-Location $root
    $Python=(Get-Command $Python).Source
    New-Item -ItemType Directory -Path $run,$cache | Out-Null
    Write-Output $run
    foreach($key in 'EPOST_TEST','EPOST_NET_TEST','EPOST_WINDOW_TEST'){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}
    $env:APPDATA=$cache
    $incomplete=$false
    if(!$Pruefstand){
        foreach($file in 'EPostChaos_Codex_Auftrag_mit_Pruefstand.zip','EPostChaos_0.7.0_Pruefstand.zip'){
            foreach($folder in "$root/Auftrag",$root){
                if(Test-Path "$folder/$file"){$Pruefstand="$folder/$file";break}
            }
            if($Pruefstand){break}
        }
    }
    $env:PATH="$KR\toolchain\bin;$env:PATH"
    if($Pruefstand){
        & $Python Labor/referenz.py extract $Pruefstand "$cache/Archiv" *> "$run/Archiv.log"
        Confirm-GameExit 'Prüfsumme oder Gruppen'
        Push-Location "$cache/Archiv"
        try{
            & $Python Labor/pruefen.py *> "$run/Referenz.log"
            if($LASTEXITCODE){$incomplete=$true}
            if((Select-String -Path "$run/Referenz.log" -Pattern ' OK$').Count -ne 6){$incomplete=$true}
        }finally{Pop-Location}
    }else{
        'BLOCKIERT – Originalarchiv fehlt.' > "$run/Referenz.log"
        $incomplete=$true
    }
    ./Bauen.ps1 -KR $KR -OpenSSL $OpenSSL -Test -TestsDir "$run/Produkt" *> "$run/Build.log"
    ./Netztest.ps1 -TestsDir "$run/Netz" *> "$run/Netz.log"
    Start-PortableTest "$root/EPostChaos.exe" "$run/Fenster" EPOST_WINDOW_TEST 1
    if(!(Test-Path "$run/Fenster/Fenstertest.png")){throw 'Fensterbeleg fehlt'}
    ./Labor/Kern.ps1 -KR $KR -Out $cache -Job matrix
    ./Labor/Bilder.ps1 -KR $KR -Root . -Dest "$run/Bilder"
    Push-Location $run
    try {
        & "$cache/matrix.exe" *> "Eingaben.log"
        Confirm-GameExit 'Direkte Proben'
        if ((Get-FileHash Headless.trace).Hash -ne (Get-FileHash Produkt/Produkt.trace).Hash){throw 'Tickspur abweichend'}
    }finally{Pop-Location}
    Get-FileHash EPostChaos.exe,EPostTLS.dll,"$cache/matrix.exe",KR_BUILD/kr_cpp.cpp,KR_BUILD/rust_module/target/release/libkr_rust.a | Format-List > "$run/Build-ID.txt"
    foreach ($job in 'A','B','Kontrolle','Diagnose','Altphase'){
        $kind=@{A='full';B='full';Kontrolle='control';Diagnose='diagnose';Altphase='old'}[$job]
        $offset=if($job -eq 'Kontrolle'){$Reserve}else{0}
        & $Python Labor/lauf.py "$cache/matrix.exe" "$run/$job" $kind $offset *> "$run/$job.log"
        Confirm-GameExit $job
    }
    if(!$Historie){
        $file="$root/Ergebnis/Basis/Quellen-0.7.0.zip"
        if(Test-Path $file){$Historie=$file}
        elseif(Test-Path "$root/Quellen-0.7.0.zip"){$Historie="$root/Quellen-0.7.0.zip"}
        elseif((Test-Path .git) -and (git rev-parse --verify --quiet '21dfefb0c32cebc26c7bf1e923d10e96633e1c5c^{commit}')){git archive --format=zip -o "$cache/07.zip" 21dfefb0c32cebc26c7bf1e923d10e96633e1c5c;Confirm-GameExit 'git archive';$Historie="$cache/07.zip"}
    }
    if($Historie){
        $histRoot=Join-Path ([IO.Path]::GetTempPath()) ('EPost-Historie-'+[guid]::NewGuid().ToString('N'))
        Expand-Archive $Historie -DestinationPath "$histRoot/07"
        try{
            & "$histRoot/07/Bauen.ps1" -KR $KR -Test *> "$run/Altbuild.log"
            ./Labor/Kern.ps1 -Root "$histRoot/07" -Out "$cache/alt" -Job matrix -Basis -KR $KR
            ./Labor/Bilder.ps1 -Root "$histRoot/07" -KR $KR -Dest "$run/Vorher" -Basis
            & "$cache/alt/matrix.exe" *> "$run/Alt-Eingaben.log"
            if($LASTEXITCODE -ne 1 -or !(Select-String '12 mutual=0 first=22 blocks=22,0' "$run/Alt-Eingaben.log")){throw '0.7.0 nicht reproduziert'}
            & $Python Labor/lauf.py "$cache/alt/matrix.exe" "$run/Alt" full *> "$run/Alt.log"
            Confirm-GameExit 'Alt'
        }finally{
            Rename-Item -LiteralPath "$histRoot/07/main.kr" -NewName 'main.kr.ref'
        }
    }else{$incomplete=$true}
    if($Pruefstand -and $Historie){
        foreach($version in 'Alt','Neu'){
            $legacy=$version -eq 'Alt'
            $src=if($legacy){"$histRoot/07"}else{$root}
            $where=if($legacy){"$cache/alt"}else{$cache}
            Copy-Item "$cache/Archiv/Labor/code/inputs.cpp" "$where/inputs.cpp"
            ./Labor/Kern.ps1 -Root $src -KR $KR -Out $where -Job originalinputs -Basis:$legacy
            $targets=if($legacy){@('Alt')}else{@('A','B')}
            foreach($target in $targets){
                New-Item -ItemType Directory -Force "$run/Formate/$target" | Out-Null
                & "$where/originalinputs.exe" > "$run/Formate/$target/inputs.txt"
                Confirm-GameExit "Originaleingaben $target"
            }
        }
        & $Python Labor/referenz.py check "$cache/Archiv/Labor/messdaten" $run *> "$run/Abgleich.log"
        Confirm-GameExit 'Originalformate'
    }
    & $Python Labor/auswerten.py $run *> "$run/Auswertung.log"
    Confirm-GameExit 'Auswertung'
    ./Labor/Portabel.ps1 -Run $run
    ./Labor/Praxis.ps1 -Root . -KR $KR -Dest "$run/Praxis"
    ./Labor/Kern.ps1 -KR $KR -Out $cache -Job ereignisse
    & "$cache/ereignisse.exe" *> "$run/Ereignisse.log"
    Confirm-GameExit 'Ereignisse'
    & $Python Labor/bildzeit.py "$run/Praxis" *> "$run/Praxis/Messung.log"
    Confirm-GameExit 'Bildzeit'
    & $Python Labor/takt.py "$run/Praxis" *> "$run/Praxis/Takt.log"
    Confirm-GameExit 'Bildabstände'
    & $Python Labor/vierer.py $run
    Confirm-GameExit 'Viererplätze'
    ./Labor/Kern.ps1 -KR $KR -Out $cache -Job kernzeit
    & "$cache/kernzeit.exe" > "$run/Kernzeit.csv"
    Confirm-GameExit 'Kernzeit'
    ./Labor/Kern.ps1 -KR $KR -Out $cache -Job bossfolge
    & "$cache/bossfolge.exe" > "$run/Bossfolge.csv"
    Confirm-GameExit 'Bossfolge'
    ./Labor/Kern.ps1 -KR $KR -Out $cache -Job platzprobe
    foreach($series in 'A','Kontrolle'){
        & "$cache/platzprobe.exe" "$run/$series/four.csv" > "$run/Statistik/Start-$series.csv"
        Confirm-GameExit "Startposition $series"
    }
    ./Labor/Ergaenzen.ps1 -Ziel "$run/Zusatz" -KR $KR -Python $Python
    ./Labor/FestePlaetze.ps1 -Ziel "$run/Zusatz/Fest" -KR $KR -Python $Python
    ./Labor/Nachtest.ps1 -Run $run -KR $KR -Python $Python
    & $Python Labor/ziele.py $run *> "$run/Ziele.log"
    Confirm-GameExit 'Endkontrolle'
    Get-ChildItem $run -Recurse -File | Sort-Object FullName | ForEach-Object {
        (Get-FileHash -LiteralPath $_.FullName).Hash+'  '+[IO.Path]::GetRelativePath($run,$_.FullName)
    } | Set-Content "$cache/SHA256SUMS.txt"
    Copy-Item "$cache/SHA256SUMS.txt" $run
    if($incomplete){Write-Warning 'Lokaler Durchlauf abgeschlossen. Externer Referenzabgleich unvollständig.';exit 2}
    exit 0
}catch{
    $_ | Out-String | Tee-Object -FilePath "$run/Fehler.log"
    exit 1
}finally{
    foreach($key in $previous.Keys){if($null -eq $previous[$key]){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}else{[Environment]::SetEnvironmentVariable($key,$previous[$key])}}
    Set-Location $start
}
