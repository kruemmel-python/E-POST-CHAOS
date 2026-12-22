param(
 [Parameter(Mandatory)][string]$Game,
 [string]$Broker='H:/KRVN_Work/Windows/KrvnBroker.exe',
 [string]$OpenSSL='C:/msys64/mingw64/bin/openssl.exe',
 [string]$Work='H:/KRVN_Work/game'
)
$ErrorActionPreference='Stop'
$folder=(New-Item -ItemType Directory -Force "$Work/run-$([guid]::NewGuid().ToString('N'))").FullName
$env:TMP=$env:TEMP=$env:APPDATA=$env:LOCALAPPDATA=$folder
$env:EPOST_KRVN_MIGRATION="1"
$env:EPOST_KRVN_CA="$folder/cert.pem"
$env:EPOST_KRVN_MODE="tcp"
$players=@{}
$clock=[Diagnostics.Stopwatch]::StartNew()
$server=$null
function Wait-KRVNFile([string]$file,[string]$pattern){
    while($clock.Elapsed.TotalSeconds -lt 30){
        if((Test-Path $file) -and (Select-String -Quiet -Path $file -Pattern $pattern)){return}
        if($server.HasExited){throw "Broker failed"}
        if($players.KRHost -and $players.KRHost.HasExited){throw "Host exited early"}
        Start-Sleep -Milliseconds 100
    }
    throw "Timeout $file"
}
Write-Output $folder
try{
    & $OpenSSL req -x509 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -nodes -days 1 -subj '/CN=localhost' -addext 'subjectAltName=IP:127.0.0.1' -keyout "$folder/key.pem" -out $env:EPOST_KRVN_CA 2> "$folder/ssl.log"
    if($LASTEXITCODE){throw 'certificate'}
    # TCP and UDP need the same port. Windows may assign a free TCP port that is reserved for UDP.
    for($i=0;$i -lt 6;$i++){
        $port=Get-Random -Minimum 14000 -Maximum 42000
        $server=Start-Process $Broker -WorkingDirectory $folder -PassThru -WindowStyle Hidden -ArgumentList "-cert cert.pem -key key.pem -listen 127.0.0.1:$port" -RedirectStandardOutput "$folder/broker.log" -RedirectStandardError "$folder/error.log"
        if(!$server.WaitForExit(350)){break}
    }
    Wait-KRVNFile "$folder/broker.log" 'READY'
    $env:EPOST_KRVN_BROKER=([regex]::Match((Get-Content "$folder/broker.log" -Raw),'tcp=(\S+)')).Groups[1].Value
    foreach($role in 'KRHost','KRA','KRB','KRViewer'){
        if($role -eq 'KRViewer'){Wait-KRVNFile "$folder/Netz-KRHost.txt" 'HOST '}
        $env:EPOST_NET_TEST=$role
        $players[$role]=Start-Process $Game -WorkingDirectory $folder -PassThru -WindowStyle Hidden
        if($role -eq 'KRHost'){Wait-KRVNFile "$folder/Netz-KRHost.txt" 'READY'}
        Start-Sleep -Milliseconds 400
    }
    $states=@()
    foreach($role in $players.Keys){
        $proc=$players[$role]
        if(!$proc.WaitForExit(60000)){throw "Timeout $role"}
        if($proc.ExitCode -ne 0){throw "$role $($proc.ExitCode)"}
        $report=Get-Content "$folder/Netz-$role.txt" -Raw
        $expect=if($role -eq 'KRHost'){'DROP '}elseif($role -eq 'KRA'){'PROMOTED '}else{'RESTORED '}
        if($report -notmatch $expect){throw "Missing $expect on $role"}
        if($role -eq 'KRA' -and $report -notmatch 'TATARUS '){throw 'TATARUS takeover missing'}
        if($role -eq 'KRViewer' -and $report -notmatch 'LATE VIEWER '){throw 'Late join missing'}
        $states+=($report.Trim() -split "\r?\n" | Where-Object {$_ -match '^(DROP |RESTORED |LATE VIEWER |PROMOTED |TATARUS )'})
    }
    @{test="KRVN migration";seconds=$clock.Elapsed.TotalSeconds;states=$states;status="PASS"}|ConvertTo-Json|Set-Content "$folder/result.json"
    Get-Content "$folder/result.json"
}finally{
    foreach($proc in @($players.Values)+@($server)){if($proc -and !$proc.HasExited){$proc.Kill();$proc.WaitForExit()}}
    foreach($f in 'key.pem','private.tmp','cert.pem'){if(Test-Path "$folder/$f"){Remove-Item -LiteralPath "$folder/$f"}}
    Remove-Item Env:EPOST_KRVN_MIGRATION -ErrorAction SilentlyContinue
    Remove-Item Env:EPOST_NET_TEST -ErrorAction SilentlyContinue
}
