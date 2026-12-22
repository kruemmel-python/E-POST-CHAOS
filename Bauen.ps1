param([string]$KrvnBin='', [string]$KR = 'H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',[switch]$Test,[string]$ServerBin='',[string]$OpenSSL='C:\msys64\mingw64',[string]$TestsDir=(Join-Path $PSScriptRoot 'Tests'))
$ErrorActionPreference = 'Stop'
$env:PATH = "$KR\toolchain\bin;$env:PATH"
$env:RUSTFLAGS='-D warnings'
Push-Location $KR
try {
    & "$KR\runtime\jdk\bin\java.exe" -cp "$KR\dist\KR-Compiler-IDE.jar" kr.compile.KrCliMain $PSScriptRoot WINDOWS
    if ($LASTEXITCODE -ne 0) { throw 'KR-Build fehlgeschlagen' }
} finally { Pop-Location }
$build = Join-Path $PSScriptRoot 'KR_BUILD'
$app = Get-ChildItem -LiteralPath $build -Filter 'epostchaos-*.exe' | Sort-Object LastWriteTime -Descending | Select-Object -First 1
if (!$app) { throw 'EPostChaos.exe fehlt' }
& "$KR/toolchain/bin/g++.exe" -std=c++20 -Wall -Wextra -Werror -fsyntax-only "-I$PSScriptRoot" "-I$KR/toolchain/include" "$build/kr_cpp.cpp"
if ($LASTEXITCODE) {throw 'Strikte C++-Prüfung fehlgeschlagen'}
& "$PSScriptRoot/Tatarus/Bauen.ps1" -KR $KR -Out $build
& "$PSScriptRoot/TLS.ps1" -OpenSSL $OpenSSL -Output $build
Copy-Item "$KR/toolchain/bin/libiconv-2.dll" "$build/libiconv-2.dll"
Copy-Item "$PSScriptRoot/libiconv-Lizenz.txt" "$build/libiconv-Lizenz.txt"
New-Item -ItemType Directory -Force "$build/assets" | Out-Null
Copy-Item -Path "$PSScriptRoot/assets/Orchester.*","$PSScriptRoot/assets/Buero*" -Destination "$build/assets"
function Copy-GameLanguages([string]$Target) {
    $out=New-Item -ItemType Directory -Force "$Target/Sprachen"
    foreach($code in 'de-DE en-GB en-US fr-FR es-ES it-IT pt-PT pt-BR nl-NL pl-PL cs-CZ tr-TR uk-UA ru-RU sv-SE da-DK ja-JP zh-CN ko-KR ar-SA'.Split(' ')){
        foreach($ext in 'txt','json'){
            Copy-Item -LiteralPath "$PSScriptRoot/Sprachen/$code.$ext" -Destination $out.FullName -Force
        }
        $book="$PSScriptRoot/Handbuch/$code"
        if(Test-Path -LiteralPath "$book/Spielanleitung.pdf"){
            $to=New-Item -ItemType Directory -Force "$Target/Handbuch/$code"
            Copy-Item -LiteralPath "$book/Spielanleitung.pdf","$book/Spielanleitung.txt" -Destination $to.FullName -Force
        }
    }
    Copy-Item -LiteralPath "$PSScriptRoot/Sprachen/Setup.json" -Destination $out.FullName -Force
    $license=New-Item -ItemType Directory -Force "$Target/Lokalisierung/i18Token"
    Copy-Item -LiteralPath "$PSScriptRoot/Lokalisierung/i18Token/LICENSE" -Destination $license.FullName -Force
}
Copy-GameLanguages $build
if(!$KrvnBin){
    $KrvnBin=Join-Path $env:TEMP 'KRVN-2.0/bin'
    & "$PSScriptRoot/KRVN/scripts/Build.ps1" -KR $KR -Out $KrvnBin -ClientOnly
}
Copy-Item -LiteralPath (Join-Path $KrvnBin 'KRVN.dll') -Destination $build -Force
if ($Test) {
    $folder = New-Item -Path $TestsDir -ItemType Directory -Force
    $env:EPOST_TEST = '1'
    try {
        $process = Start-Process -FilePath $app.FullName -WorkingDirectory $folder.FullName -PassThru -Wait -WindowStyle Hidden
        Get-Content (Join-Path $folder.FullName 'Testbericht.txt')
        if ($process.ExitCode -ne 0) { throw "Test fehlgeschlagen ($($process.ExitCode))" }
    } finally { Remove-Item Env:EPOST_TEST }
}
$release = New-Item -ItemType Directory -Force -Path (Join-Path $PSScriptRoot 'EPostChaos-2.1.0')
Copy-GameLanguages $release.FullName
New-Item -ItemType Directory -Force "$($release.FullName)/docs" | Out-Null
Copy-Item "$PSScriptRoot/krvn_adapter/README.md" "$($release.FullName)/docs/Internetraum.md"
Copy-Item "$PSScriptRoot/KRVN/docs/Broker.md" "$($release.FullName)/docs/Broker.md"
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
foreach ($tls in 'KRVN.dll','libiconv-2.dll','libiconv-Lizenz.txt','EPostTLS.dll','EPostTatarus.dll','OpenSSL-Lizenz.txt') {Copy-Item -LiteralPath (Join-Path $build $tls) -Destination $release.FullName}
foreach ($file in @('KRVN.dll','libiconv-2.dll','EPostTLS.dll','EPostTatarus.dll','OpenSSL-Lizenz.txt','SDL3.dll','SDL3-Lizenz.txt','EPostChaos.exe')) {
    $src=Join-Path $release.FullName $file
    $dst=Join-Path $PSScriptRoot $file
    if (!(Test-Path -LiteralPath $dst) -or (Get-FileHash -LiteralPath $src).Hash -ne (Get-FileHash -LiteralPath $dst).Hash) {
        Copy-Item -LiteralPath $src -Destination $dst
    }
}

Compress-Archive -LiteralPath "$PSScriptRoot/Tatarus" -DestinationPath "$($release.FullName)/TATARUS-Quellen.zip" -Force
foreach($relative in 'Online/Sprachen.py','Online/Sprachtest.py','docs/Online210.html','docs/DauerWM210.md','docs/Freitag210.md','docs/TV200.md','docs/Donnerstag200.md','docs/Sprachen180.md','docs/Mittwoch170.md','docs/Stadt170.md','docs/Kampf170.md','docs/Wirtschaft170.md','docs/Control170.md','Online/Vorstand.py','Online/Vorstandtest.py','docs/Bau160.md','docs/Vorstand160.md','docs/Wirtschaft160.md','docs/Personal160.md','docs/Konzern160.md','Installieren.ps1','Online/Relay.py','Online/Relaytest.py','docs/Mehrspieler.md','docs/Modi100.md','docs/Figuren100.md','docs/images/schichtplan.png','docs/images/headset.png','Mods/Nachtschalter.epmod','docs/Mods.md','docs/Modi110.md','docs/Figuren110.md','Online/Verzeichnis.py','Online/Server.py','Online/Saison.py','docs/Modi120.md','docs/Figuren120.md','docs/Studio120.md','docs/images/modi140-montag.png','docs/images/modi140-kaffee.png','docs/images/modi140-dark-ralf.png','docs/Modi140.md','docs/Figuren140.md','docs/images/figuren140.png','docs/images/drbug140.png','docs/images/merge140.png','docs/Netzabnahme140.md','docs/Leben140.md','docs/images/leben140.png','docs/Modi130.md','docs/Figuren130.md','docs/Studio130.md','docs/images/modi130-arbeitstag.png','docs/images/modi130-kuendigungsroyale.png','docs/images/modi130-pokal64.png','docs/images/modi130-projekt-nachtschicht.png','assets/Buero0.pcm','assets/Buero1.pcm','assets/Buero2.pcm','assets/Buero3.pcm','assets/Buero4.pcm','assets/Buero-Lizenzen.md','assets/Orchester.epc','assets/Orchester.json','Setup.ps1','Online/Servertest.py','Online/Serverbau.py','Online/Serverkern.cpp','Online/Serververwaltung.py','Musikimport.ps1','docs/Leben150.md','docs/Control151.md','docs/Modi150.md','docs/Figuren150.md','docs/Netzabnahme150.md'){
    $target=Join-Path $release.FullName $relative
    New-Item -ItemType Directory -Force -Path (Split-Path -Parent $target) | Out-Null
    $sourceRelative = $relative -replace '^docs/', 'Dokumentation/'
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $sourceRelative) -Destination $target
}

$mods=New-Item -ItemType Directory -Force -Path "$build/Mods"
Copy-Item -LiteralPath "$PSScriptRoot/Mods/Nachtschalter.epmod" -Destination $mods.FullName
if($ServerBin){
    foreach($runtime in 'EPostServer.dll','libepostserver.so'){
        Copy-Item -LiteralPath (Join-Path $ServerBin $runtime) -Destination (Join-Path $release.FullName "Online/$runtime")
    }
}
