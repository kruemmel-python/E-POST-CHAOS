#requires -Version 7.0
param(
 [ValidateSet('Kurz','Basis','Kandidat','Vergleich','Schluss','Praxis','Komplett')][string]$Modus='Kurz',
 [string]$Projekt=(Split-Path -Parent $PSScriptRoot),[string]$BasisProjekt='',
 [string]$Tools090="$PSScriptRoot/../Auftrag/Codex090",[string]$Historie='',
 [string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
 [string]$OpenSSL='C:\msys64\mingw64',[string]$Python='python',
 [string]$Ausgabe="$PSScriptRoot/../Ergebnis",[string]$BasisLauf='',[string]$KandidatLauf='',
 [switch]$FreigabeSchluss,[ValidateRange(70000,9000000)][int]$Versatz=70000,
 [switch]$Balance,[switch]$Dauer
)
$ErrorActionPreference='Stop'
$target=(New-Item -ItemType Directory -Path (Join-Path $Ausgabe ('Labor090-'+[guid]::NewGuid().ToString('N')))).FullName
Write-Output $target
$script:status=0
function Write-Check([string]$Name,[int]$Code,[string]$Text){
    if($Code -eq 1 -or $script:status -eq 0){$script:status=$Code}
    $label=@('BESTANDEN','FEHLGESCHLAGEN','OFFEN')[$Code]
    "$label  $Name  $Text" | Tee-Object "$target/Status.txt" -Append | Out-Host
}
function Invoke-Verified([string]$Name,[string]$Exe,[string[]]$Params){
    & $Exe @Params *> "$target/$Name.log"
    if($LASTEXITCODE){throw "$Name meldet $LASTEXITCODE"}
    Write-Check $Name 0 "$Name.log"
}
function Get-ValidatedRun([string]$Path){
    $folder=(Resolve-Path -LiteralPath $Path).Path
    if((Split-Path $folder -Leaf) -notmatch '^Abnahme-\d{8}-\d{6}-[a-f0-9]{5}$'){throw "Lauf-ID ungültig $folder"}
    foreach($part in 'A','B','Kontrolle'){
        if(!(Test-Path "$folder/$part/duels.csv")){throw "Fehlende Reihe $part"}
    }
    return $folder
}
function Start-Measurement([string]$Root,[string]$Name){
    $prior=@(Get-ChildItem "$Root/Ergebnis/Abnahme-*" -Directory -ErrorAction SilentlyContinue | ForEach-Object FullName)
    $params=@('-NoProfile','-File',"$Root/Labor/Validieren.ps1",'-KR',$KR,'-OpenSSL',$OpenSSL,'-Python',$Python,'-Reserve',60000)
    if(Test-Path "$Tools090/EPostChaos_0.7.0_Pruefstand.zip"){$params+=@('-Pruefstand',"$Tools090/EPostChaos_0.7.0_Pruefstand.zip")}
    if($Historie -and (Test-Path $Historie)){$params+=@('-Historie',(Resolve-Path $Historie).Path)}
    & pwsh @params *> "$target/$Name.log"
    $rc=$LASTEXITCODE
    if($rc -notin 0,2){throw "Validieren fehlgeschlagen ($rc)"}
    $Lauf=Get-ValidatedRun (Get-Content "$target/$Name.log" -First 1)
    if($Lauf -in $prior -or (Split-Path $Lauf -Parent) -ne (Resolve-Path "$Root/Ergebnis").Path){throw 'Kein neuer Lauf'}
    Write-Check $Name $rc "$Lauf"
    if(Test-Path "$Lauf/Statistik/Ziele.csv"){
        foreach($row in Import-Csv "$Lauf/Statistik/Ziele.csv"){
            if($row.Status -ne 'BESTANDEN'){Write-Check $row.Metrik 1 "$($row.Gruppe) $($row.Wert)"}
        }
    }else{Write-Check 'Ziele' 2 'Ziele.csv fehlt'}
    if(Test-Path "$Tools090/Vergleich082.py"){
        Invoke-Verified "Referenz-$Name" $Python @("$Tools090/Vergleich082.py",$Lauf,"$target/Referenz-$Name")
    }
    foreach($offset in 40000,50000){Start-Control $Root $Lauf $offset}
    if($Name -eq 'Kandidat'){
        Invoke-Verified 'Zusatz090' pwsh @('-NoProfile','-File',"$PSScriptRoot/Zusatz090.ps1",'-Projekt',$Root,'-Lauf',$Lauf,'-Ziel',"$target/Zusatz090",'-KR',$KR,'-Python',$Python)
    }
    return $Lauf
}
function Start-Control([string]$Root,[string]$Run,[int]$Offset){
    $id=Split-Path $Run -Leaf
    $dest="$target/$id-$Offset"
    Invoke-Verified "$id-$Offset" $Python @("$Root/Labor/lauf.py","$Root/tmp/$id/matrix.exe",$dest,'control',$Offset)
}
$before=@{}
foreach($key in 'PATH','APPDATA','RUSTFLAGS','EPOST_LANGTEST','EPOST_TEST','EPOST_WINDOW_TEST','EPOST_NET_TEST'){
    $before[$key]=[Environment]::GetEnvironmentVariable($key)
    if($key -like 'EPOST*'){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}
}
try{
    $Projekt=(Resolve-Path $Projekt).Path
    $env:PATH="$KR/toolchain/bin;$env:PATH"
    $env:APPDATA=$target
    if(!(Get-Command $Python -ErrorAction SilentlyContinue) -or !(Test-Path "$KR/dist/KR-Compiler-IDE.jar")){
        Write-Check 'Werkzeuge' 2 'KR oder Python fehlt'
    }else{
        $Python=(Get-Command $Python).Source
        if($Modus -eq 'Kurz'){
            Invoke-Verified 'Produkt' pwsh @('-NoProfile','-File',"$Projekt/Bauen.ps1",'-KR',$KR,'-OpenSSL',$OpenSSL,'-Test','-TestsDir',"$target/Produkt")
            Invoke-Verified 'Build' pwsh @('-NoProfile','-File',"$PSScriptRoot/Kern.ps1",'-Root',$Projekt,'-KR',$KR,'-Out',"$target/Kern",'-Job','schicht')
            Invoke-Verified 'Schicht' "$target/Kern/schicht.exe" @()
        }else{
            if(Test-Path "$Tools090/SHA256SUMS"){
                foreach($line in Get-Content "$Tools090/SHA256SUMS"){
                    if($line -notmatch '^([a-f0-9]{64})  ([^/\\]+)$' -or (Get-FileHash "$Tools090/$($Matches[2])").Hash -ne $Matches[1]){throw 'Manifest abweichend'}
                }
            }else{Write-Check 'Externe Referenz' 2 'Begleitpaket fehlt'}
            if($BasisProjekt){$BasisProjekt=(Resolve-Path $BasisProjekt).Path}
            if($Modus -in 'Basis','Komplett'){
                if(!$BasisProjekt){Write-Check 'Basis' 2 'Getrennte Basis erforderlich'}
                else{$BasisLauf=Start-Measurement $BasisProjekt 'Basis'}
            }
            if($Modus -in 'Kandidat','Komplett'){$KandidatLauf=Start-Measurement $Projekt 'Kandidat'}
            if($Modus -in 'Vergleich','Komplett','Schluss'){
                if(!$BasisLauf -or !$KandidatLauf -or !$BasisProjekt){Write-Check 'Vergleich' 2 'Laufpfade und BasisProjekt fehlen'}
                else{
                    $BasisLauf=Get-ValidatedRun $BasisLauf
                    $KandidatLauf=Get-ValidatedRun $KandidatLauf
                    $extra=@()
                    foreach($offset in 40000,50000){
                        foreach($entry in @(@($BasisProjekt,$BasisLauf),@($Projekt,$KandidatLauf))){
                            $dest="$target/$(Split-Path $entry[1] -Leaf)-$offset"
                            if(!(Test-Path $dest)){Start-Control $entry[0] $entry[1] $offset}
                            $extra+=$dest
                        }
                    }
                    $analyse=@("$PSScriptRoot/vergleich090.py")
                    if($Balance){$analyse+="--balance"}
                    Invoke-Verified 'Vergleich' $Python ($analyse+@("$target/Statistik",$BasisLauf,$KandidatLauf)+$extra)
                    if($Modus -in 'Schluss','Komplett'){
                        if(!$FreigabeSchluss -or $script:status -eq 1){Write-Check 'Reserve' 2 'Freigabe fehlt oder Fehler'}
                        else{
                            New-Item -ItemType File -Path "$Ausgabe/Verbraucht-$Versatz" | Out-Null
                            Start-Control $BasisProjekt $BasisLauf $Versatz
                            Start-Control $Projekt $KandidatLauf $Versatz
                            Invoke-Verified 'Schluss' $Python ($analyse+@("$target/Schluss","$target/$(Split-Path $BasisLauf -Leaf)-$Versatz","$target/$(Split-Path $KandidatLauf -Leaf)-$Versatz"))
                        }
                    }
                }
            }
            if($Modus -in 'Praxis','Komplett'){
                Invoke-Verified 'Praxis' pwsh @('-NoProfile','-File',"$PSScriptRoot/Praxis090.ps1",'-Projekt',$Projekt,'-Basis',$BasisProjekt,'-Ziel',"$target/Praxis",'-KR',$KR,'-Python',$Python)
                if($Dauer){Invoke-Verified 'Dauer' pwsh @('-NoProfile','-File',"$PSScriptRoot/Dauer.ps1",'-Spiel',"$Projekt/EPostChaos-0.9.0",'-Ziel',"$target/Dauer")}
                else{Write-Check 'Dauer' 2 'Ohne -Dauer'}
                Write-Check 'Externe Praxis' 2 'Geräte und Freiwillige mit Labor/Spielertest.md prüfen'
            }
        }
    }
}catch{Write-Check 'Ausführung' 1 "$_"}finally{
    foreach($key in $before.Keys){if($null -eq $before[$key]){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}else{[Environment]::SetEnvironmentVariable($key,$before[$key])}}
}
exit $script:status
