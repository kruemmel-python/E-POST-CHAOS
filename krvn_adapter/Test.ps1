param(
 [Parameter(Mandatory)][string]$Game,
 [string]$Broker='H:/KRVN_Work/Windows/KrvnBroker.exe',
 [string]$OpenSSL='C:/msys64/mingw64/bin/openssl.exe',
 [string]$Work='H:/KRVN_Work/game',
 [switch]$Cancel,
 [switch]$Stress,
 [switch]$TV,
 [switch]$Public,
 [ValidateRange(0,2)][int]$Show=0,
 [switch]$Mixed
)
$ErrorActionPreference='Stop'
$folder=(New-Item -ItemType Directory -Force "$Work/run-$([guid]::NewGuid().ToString('N'))").FullName
$env:TMP=$env:TEMP=$env:APPDATA=$env:LOCALAPPDATA=$folder
if($Public -and $Cancel){throw "Cancel uses private invitations"}
if($Show){$TV=$true}
$env:EPOST_KRVN_PUBLIC=if($Public){'1'}else{'0'}
$env:EPOST_KRVN_SHOW="$Show"
$env:EPOST_KRVN_TV=if($TV){'1'}else{'0'}
$env:EPOST_KRVN_CANCEL=if($Cancel){'1'}else{'0'}
$env:EPOST_KRVN_STRESS=if($Stress){'1'}else{'0'}
$env:EPOST_KRVN_CA="$folder/cert.pem"
$env:EPOST_KRVN_MODE=if($Mixed){'auto'}else{'tcp'}
$env:EPOST_KRVN_MIXED=if($Mixed){'1'}else{'0'}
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
    $server=Start-Process $Broker -WorkingDirectory $folder -PassThru -WindowStyle Hidden -ArgumentList '-cert cert.pem -key key.pem -listen 127.0.0.1:0' -RedirectStandardOutput "$folder/broker.log" -RedirectStandardError "$folder/error.log"
    Wait-KRVNFile "$folder/broker.log" 'READY'
    $env:EPOST_KRVN_BROKER=([regex]::Match((Get-Content "$folder/broker.log" -Raw),'tcp=(\S+)')).Groups[1].Value
    foreach($role in 'KRHost','KRA','KRB','KRViewer'){
        $env:EPOST_NET_TEST=$role
        $players[$role]=Start-Process $Game -WorkingDirectory $folder -PassThru -WindowStyle Hidden
        if($role -eq 'KRHost'){Wait-KRVNFile "$folder/Netz-KRHost.txt" 'READY'}
    }
    $states=@()
    foreach($role in $players.Keys){
        $proc=$players[$role]
        if(!$proc.WaitForExit(50000)){throw "Timeout $role"}
        if($proc.ExitCode -ne 0){throw "$role $($proc.ExitCode)"}
        $states+=(Select-String -Path "$folder/Netz-$role.txt" -Pattern '^RESULT ').Line
    }
    if($states.Count -ne 4 -or !$states[0] -or @($states|Sort-Object -Unique).Count -ne 1){throw "state mismatch $states"}
    $report=Get-Content "$folder/Netz-KRHost.txt" -Raw
    if($Mixed -and ($report -notmatch 'path direct' -or $report -notmatch 'path relay')){throw 'missing direct/relay'}
    if(!$Mixed -and ([regex]::Matches($report,'path tcp')).Count -ne 3){throw 'missing tcp'}
    if($Public){
        foreach($guest in 'KRA','KRB','KRViewer'){
            if(!(Select-String -Path "$folder/Netz-$guest.txt" -Pattern '^LISTED JOIN')){throw "Room discovery failed for $guest"}
        }
    }
    $name=if($Show -eq 1){'WM210'}elseif($Show -eq 2){'Firma210'}elseif($TV){'TV200'}elseif($Stress){'G03'}elseif($Cancel){'G02'}else{'G01'}
    @{test=$name;public=[bool]$Public;mixed=[bool]$Mixed;seconds=$clock.Elapsed.TotalSeconds;state=$states[0];status='PASS'}|ConvertTo-Json|Set-Content "$folder/result.json"
    Get-Content "$folder/result.json"
}finally{
    foreach($proc in @($players.Values)+@($server)){if($proc -and !$proc.HasExited){$proc.Kill();$proc.WaitForExit()}}
    foreach($f in 'key.pem','private.tmp','cert.pem'){if(Test-Path "$folder/$f"){Remove-Item -LiteralPath "$folder/$f"}}
    Remove-Item Env:EPOST_KRVN_TV -ErrorAction SilentlyContinue
    Remove-Item Env:EPOST_NET_TEST -ErrorAction SilentlyContinue
}
