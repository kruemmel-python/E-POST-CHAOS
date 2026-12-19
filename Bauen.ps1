param([string]$KR = 'H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',[switch]$Test)
$ErrorActionPreference = 'Stop'
$env:PATH = "$KR\toolchain\bin;$env:PATH"
Push-Location $KR
try {
    & "$KR\runtime\jdk\bin\java.exe" -cp "$KR\dist\KR-Compiler-IDE.jar" kr.compile.KrCliMain $PSScriptRoot WINDOWS
    if ($LASTEXITCODE -ne 0) { throw 'KR-Build fehlgeschlagen' }
} finally { Pop-Location }
$build = Join-Path $PSScriptRoot 'KR_BUILD'
$app = Get-ChildItem -LiteralPath $build -Filter 'epostchaos-*.exe' | Sort-Object LastWriteTime -Descending | Select-Object -First 1
if (!$app) { throw 'EPostChaos.exe fehlt' }
if ($Test) {
    $folder = New-Item -Path (Join-Path $PSScriptRoot 'Tests') -ItemType Directory -Force
    $env:EPOST_TEST = '1'
    try {
        $process = Start-Process -FilePath $app.FullName -WorkingDirectory $folder.FullName -PassThru -Wait -WindowStyle Hidden
        Get-Content (Join-Path $folder.FullName 'Testbericht.txt')
        if ($process.ExitCode -ne 0) { throw "Test fehlgeschlagen ($($process.ExitCode))" }
    } finally { Remove-Item Env:EPOST_TEST }
}
$release = New-Item -ItemType Directory -Force -Path (Join-Path $PSScriptRoot 'EPostChaos-0.7.0')
$manual = Join-Path $PSScriptRoot 'output\pdf\Spielanleitung.pdf'
if (!(Test-Path -LiteralPath $manual)) { $manual = Join-Path $PSScriptRoot 'Spielanleitung.pdf' }
if (Test-Path -LiteralPath $manual) {
    Copy-Item -LiteralPath $manual -Destination $release.FullName
    foreach ($target in @($PSScriptRoot,$build)) {
        if ($manual -ne (Join-Path $target 'Spielanleitung.pdf')) { Copy-Item -LiteralPath $manual -Destination $target }
    }
}
Copy-Item -LiteralPath (Join-Path $build 'SDL3.dll') -Destination $release.FullName
Copy-Item -LiteralPath "$KR\toolchain\licenses\sdl3\LICENSE.txt" -Destination (Join-Path $release.FullName 'SDL3-Lizenz.txt')
Copy-Item -LiteralPath $app.FullName -Destination (Join-Path $release.FullName 'EPostChaos.exe')
Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'Spielanleitung.txt') -Destination $release.FullName
foreach ($file in @('SDL3.dll','SDL3-Lizenz.txt','EPostChaos.exe')) {
    $src=Join-Path $release.FullName $file
    $dst=Join-Path $PSScriptRoot $file
    if (!(Test-Path -LiteralPath $dst) -or (Get-FileHash -LiteralPath $src).Hash -ne (Get-FileHash -LiteralPath $dst).Hash) {
        Copy-Item -LiteralPath $src -Destination $dst
    }
}
