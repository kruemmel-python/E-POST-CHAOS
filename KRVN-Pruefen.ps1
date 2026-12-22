param([Parameter(Mandatory)][string]$KR,[string]$Work='H:/KRVN_Work',[string]$Python='python',[string]$OpenSSL='C:/msys64/mingw64/bin/openssl.exe',[string]$ServerBin='',[switch]$Linux)
$ErrorActionPreference='Stop'
function Assert-Exit([string]$name){if($LASTEXITCODE){throw "$name ($LASTEXITCODE)"}}
$Work=(New-Item -ItemType Directory -Force $Work).FullName
$run=(New-Item -ItemType Directory -Force "$Work/run-$([guid]::NewGuid().ToString('N'))").FullName
New-Item -ItemType Directory -Force "$Work/tmp","$Work/profile","$Work/data"|Out-Null
$env:TEMP=$env:TMP=$env:TMPDIR="$Work/tmp"
$env:GOCACHE="$Work/go-cache"
$env:GOPATH="$Work/go"
$env:GOENV='off'
$env:GOTOOLCHAIN='local'
$env:GOPROXY='off'
$env:GOFLAGS='-buildvcs=false'
$env:JAVA_TOOL_OPTIONS="-Djava.io.tmpdir=$Work/tmp -Duser.home=$Work/profile"
$env:CARGO_HOME="$Work/cargo"
$env:LOCALAPPDATA=$env:APPDATA="$Work/data"
$env:USERPROFILE=$env:HOME="$Work/profile"
$env:PYTHONDONTWRITEBYTECODE="1"
$env:PYTHONUTF8="1"
$env:PATH="$KR/toolchain/bin;$env:PATH"
$ps=(Get-Process -Id $PID).Path
Set-Location $PSScriptRoot
$isolated="$run/KRVN independent"
Copy-Item -Recurse KRVN $isolated
Push-Location $isolated
try {
 & ./scripts/Build.ps1 -KR $KR -Out "$run/bin" -Work $Work
 & $Python tests/abi.py "$run/bin/KRVN.dll"
 Assert-Exit ABI
 & $Python tests/smoke.py "$run/bin" --openssl $OpenSSL
 Assert-Exit Transfer
 & "$KR/toolchain/rust/bin/rustc.exe" --test -D warnings protocol/codec.rs -o "$run/codec.exe"
 Assert-Exit Rust
 & "$run/codec.exe"
 Assert-Exit Codec
 go test -timeout 8m -parallel 4 -json -count=1 ./udp ./transport > "$run/go.jsonl"
 Assert-Exit Transport
 if($Linux){
  & ./scripts/Build.ps1 -KR $KR -Out "$run/linux" -Work $Work -Linux
  $lx=(& wsl -d Ubuntu -- wslpath -a ($run.Replace('\','/'))).Trim()
  & wsl -d Ubuntu -- env "TMPDIR=$lx" PYTHONDONTWRITEBYTECODE=1 sh scripts/Linux.sh "$lx/linux" --selftest
  Assert-Exit Linux
 }
 & $ps -NoProfile -File scripts/L01.ps1 -Work "$run/load"
 Assert-Exit L01
}finally{Pop-Location}
& ./Bauen.ps1 -KR $KR -KrvnBin "$run/bin" -Test -TestsDir "$run/game" -ServerBin $ServerBin
$game="$PSScriptRoot/EPostChaos-2.1.0/EPostChaos.exe"
& ./Netztest.ps1 -Exe $game -TestsDir "$run/Netz"
& $Python Online/Relaytest.py --spiel $game --openssl $OpenSSL
Assert-Exit Legacy
foreach($mix in $false,$true){
 foreach($variant in 'base','cancel','stress'){
  $extra=@()
  if($mix){$extra+='-Mixed'}
  if($variant -ne 'base'){$extra+='-'+$variant}
  & $ps -NoProfile -File krvn_adapter/Test.ps1 -Game $game -Broker "$run/bin/KrvnBroker.exe" -OpenSSL $OpenSSL -Work "$run/scenarios" @extra
  Assert-Exit $variant
 }
}
foreach($variant in @(@('-Public','-Mixed'),@('-Public','-TV'),@('-Public','-Show','1'),@('-Public','-Show','2'))){
 & $ps -NoProfile -File krvn_adapter/Test.ps1 -Game $game -Broker "$run/bin/KrvnBroker.exe" -OpenSSL $OpenSSL -Work "$run/scenarios" @variant
 Assert-Exit Public
}
& $ps -NoProfile -File krvn_adapter/Migration.ps1 -Game $game -Broker "$run/bin/KrvnBroker.exe" -OpenSSL $OpenSSL -Work "$run/scenarios"
Assert-Exit Migration
& $Python Online/Welttest.py
Assert-Exit Weltrangliste
Write-Output "KRVN tests completed in $run"
