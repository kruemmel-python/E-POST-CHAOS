#requires -Version 7.0
param([Parameter(Mandatory)][string]$Projekt,[Parameter(Mandatory)][string]$Basis,
[Parameter(Mandatory)][string]$Ziel,[Parameter(Mandatory)][string]$KR,[string]$Python='python',
[ValidateSet('Alle','Bild','Netz')][string]$Teil='Alle')
$ErrorActionPreference='Stop'
$Ziel=(New-Item -ItemType Directory -Path $Ziel).FullName
$Projekt=(Resolve-Path $Projekt).Path
$Basis=(Resolve-Path $Basis).Path
$before=@{}
foreach($key in 'PATH','APPDATA','EPOST_LANGTEST','EPOST_TEST','EPOST_WINDOW_TEST','EPOST_NET_TEST'){
    $before[$key]=[Environment]::GetEnvironmentVariable($key)
    if($key -like 'EPOST*'){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}
}
try{
    $env:PATH="$KR/toolchain/bin;$env:PATH"
    $env:APPDATA=$Ziel
    if($Teil -ne 'Bild'){
        foreach($delay in 0,40,80,150,81){
            $extra=if($delay -eq 81){@(80,'jitter')}else{@($delay)}
            $name=if($delay -eq 81){'80-Jitter'}else{"$delay"}
            & $Python "$PSScriptRoot/verzoegerung.py" "$Projekt/EPostChaos.exe" "$Ziel/Netz-$name" @extra
            if($LASTEXITCODE){throw "Netz $name"}
        }
    }
    if($Teil -ne 'Netz'){
        foreach($v in 82,90){
            $source=if($v -eq 82){$Basis}else{$Projekt}
            & "$KR/toolchain/bin/g++.exe" -std=c++20 -Wall -Wextra -Werror "-DBUILD_NO=$v" "-I$source" "$PSScriptRoot/takt090.cpp" -o "$Ziel/Takt$v.exe"
            if($LASTEXITCODE){throw 'Taktmodell Build'}
            & "$Ziel/Takt$v.exe" > "$Ziel/Modell$v.csv"
            if($LASTEXITCODE){throw 'Taktmodell'}
        }
        foreach($i in 1,2,3){
            foreach($v in 82,90){
                $source=if($v -eq 82){$Basis}else{$Projekt}
                $dest="$Ziel/$i-$v"
                & "$source/Labor/Praxis.ps1" -KR $KR -Root $source -Dest $dest
                & $Python "$source/Labor/bildzeit.py" $dest > "$dest/Messung.log"
                if($LASTEXITCODE){throw 'Bildzeit'}
                & $Python "$source/Labor/takt.py" $dest > "$dest/Takt.log"
                if($LASTEXITCODE){throw 'Bildabstände'}
            }
        }
        & $Python "$PSScriptRoot/bild090.py" $Ziel
        if($LASTEXITCODE){throw 'Auswertung'}
    }
}finally{
    foreach($key in $before.Keys){if($null -eq $before[$key]){Remove-Item -LiteralPath "Env:$key" -ErrorAction SilentlyContinue}else{[Environment]::SetEnvironmentVariable($key,$before[$key])}}
}