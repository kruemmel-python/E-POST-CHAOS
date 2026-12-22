# PowerShell 7. Check the service credentials before distributing endpoints.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Spielordner,
    [Parameter(Mandatory)][ValidateCount(1,16)][string[]]$Vermittler,
    [string]$TestCA
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath $Spielordner).ProviderPath
if (!(Test-Path -LiteralPath (Join-Path $root 'EPostChaos.exe') -PathType Leaf)){throw 'EPostChaos.exe fehlt'}
$file=Join-Path $root 'KRVN-Broker.txt'
if(Test-Path -LiteralPath $file){throw 'KRVN-Broker.txt existiert bereits. Prüfe die vorhandene Konfiguration.'}
$names=[Collections.Generic.List[string]]::new()
foreach($address in $Vermittler){
    if($address -cnotmatch '^(\[[0-9A-Fa-f:]+\]|[A-Za-z0-9.-]{1,253}):([0-9]{1,5})$'){throw 'Dienstname und Port erforderlich'}
    $serverName=$Matches[1].Trim('[',']')
    $port=[int]$Matches[2]
    if($port -lt 1 -or $port -gt 65535 -or [Uri]::CheckHostName($serverName) -eq 'Unknown'){throw 'Ungültige Adresse'}
    if($names.Contains($address)){continue}
    $socket=[Net.Sockets.TcpClient]::new()
    $transport=$null
    try {
        $limit=[Threading.CancellationTokenSource]::new(7000)
        $null=$socket.ConnectAsync($serverName,$port,$limit.Token).AsTask().GetAwaiter().GetResult()
        $transport=[Net.Security.SslStream]::new($socket.GetStream(),$false)
        $opts=[Net.Security.SslClientAuthenticationOptions]::new()
        $opts.TargetHost=$serverName
        $opts.EnabledSslProtocols=[Security.Authentication.SslProtocols]::Tls13
        if($TestCA){
            if($serverName -notin '127.0.0.1','::1','localhost'){throw 'Test-CA nur für lokale Prüfungen'}
            $policy=[Security.Cryptography.X509Certificates.X509ChainPolicy]::new()
            $policy.TrustMode='CustomRootTrust'
            $null=$policy.CustomTrustStore.Add([Security.Cryptography.X509Certificates.X509Certificate2]::CreateFromPem([IO.File]::ReadAllText($TestCA)))
            $opts.CertificateChainPolicy=$policy
        }
        $null=$transport.AuthenticateAsClientAsync($opts,$limit.Token).GetAwaiter().GetResult()
        $names.Add($address)
    }finally{
        if($transport){$transport.Dispose()}
        $socket.Dispose()
        $limit.Dispose()
    }
}
$stream=[IO.File]::Open($file,'CreateNew','Write','None')
try{
    $bytes=[Text.Encoding]::UTF8.GetBytes(($names -join "`n")+"`n")
    $stream.Write($bytes,0,$bytes.Length)
}finally{$stream.Dispose()}
Write-Output $file
