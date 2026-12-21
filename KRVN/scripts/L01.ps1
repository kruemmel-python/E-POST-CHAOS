# Windows endurance check. Own workload, no administrator privileges.
param([string]$Work='H:\KRVN_Work\transport')
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot/..").Path
$base=(New-Item -ItemType Directory -Force -Path "$Work/L01-$(Get-Date -Format yyyyMMdd-HHmmss)").FullName
Push-Location $root
try {
    New-Item -ItemType Directory -Force "$base/tmp","$base/cache" | Out-Null
    $env:TEMP=$env:TMP=$env:GOTMPDIR="$base/tmp"
    $env:GOPATH="$base/go"
    $env:GOCACHE="$base/cache"
    $env:GOENV='off'
    $env:GOTOOLCHAIN='local'
    $env:GOPROXY='off'
    $env:KRVN_L01='yes'
    go test -c -o "$base/long.exe" ./transport
    if($LASTEXITCODE){throw 'L01 test build failed'}
    $process=Start-Process -FilePath "$base/long.exe" -ArgumentList "-test.run=^TestL01$","-test.v","-test.timeout=9m" -RedirectStandardOutput "$base/L01.log" -RedirectStandardError "$base/L01.err" -WindowStyle Hidden -PassThru
    Write-Output "L01 $base"
    $watch=[Diagnostics.Stopwatch]::StartNew()
    while(!$process.HasExited){
        $process.Refresh()
        $tw=@(Get-NetTCPConnection -State TimeWait -LocalAddress 127.0.0.1 -ErrorAction SilentlyContinue).Count
        if($process.HasExited){break}
        [pscustomobject]@{
            sec=$watch.Elapsed.TotalSeconds
            handles=$process.HandleCount
            rss=$process.WorkingSet64
            peak=$process.PeakWorkingSet64
            cpu=$process.TotalProcessorTime.TotalSeconds
            timewaitAllLocalhost=$tw
        } | ConvertTo-Json -Compress | Add-Content "$base/L01.jsonl"
        $null=$process.WaitForExit(10000)
    }
    Get-Content "$base/L01.log" -Tail 4
    if($process.ExitCode){throw "L01 failed ($($process.ExitCode))"}
} finally {
    Pop-Location
}
