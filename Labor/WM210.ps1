param([Parameter(Mandatory)][string]$Lab,[Parameter(Mandatory)][string]$Broker,[string]$OpenSSL='openssl.exe')
$ErrorActionPreference='Stop'
$dir=(Resolve-Path $Lab).Path
$work=(New-Item -ItemType Directory -Path "$dir/run-$([guid]::NewGuid().ToString('N'))").FullName
Set-Location $work
$env:TMP=$env:TEMP=$env:APPDATA=$env:LOCALAPPDATA=$work
$env:EPOST_KRVN_CA="$work/cert.pem"
$env:EPOST_KRVN_MODE='tcp'
& $OpenSSL req -x509 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -nodes -days 1 -subj '/CN=localhost' -addext 'subjectAltName=IP:127.0.0.1' -keyout "$work/key.pem" -out $env:EPOST_KRVN_CA 2> "$work/ssl.log"
if($LASTEXITCODE){throw 'cert'}
Write-Output $work
$service=Start-Process $Broker -WorkingDirectory $work -PassThru -WindowStyle Hidden -ArgumentList '-cert cert.pem -key key.pem -listen 127.0.0.1:0 -ttl 16s' -RedirectStandardOutput "$work/broker.log" -RedirectStandardError "$work/error.log"
try{
  Start-Sleep -Seconds 1
  $env:EPOST_KRVN_BROKER=([regex]::Match((Get-Content "$work/broker.log" -Raw),'tcp=(\S+)')).Groups[1].Value
  $env:EPOST_WM_AUTO='1'
  $sender=Start-Process "$dir/WM210.exe" -PassThru -WorkingDirectory $work -WindowStyle Hidden
  Start-Sleep -Seconds 4
  $env:EPOST_WM_AUTO='0'
  $guest=Start-Process "$dir/WM210.exe" -PassThru -WorkingDirectory $work -WindowStyle Hidden
  if(!$sender.WaitForExit(60000)){throw "host timeout"}
  if(!$guest.WaitForExit(60000)){throw "guest timeout"}
  "Host $($sender.ExitCode), guest $($guest.ExitCode)"
  Get-Content TVHost.txt; Get-Content TVGuest.txt|Select-Object -Last 2
  if($guest.ExitCode -or $sender.ExitCode){throw 'FAIL'}
}finally{
  foreach($proc in @($service,$sender,$guest)){if($proc -and !$proc.HasExited){$proc.Kill()}}
  Remove-Item -LiteralPath "$work/key.pem"
}