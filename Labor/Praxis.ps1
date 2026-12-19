param([string]$KR,[string]$Root,[string]$Dest,[switch]$Basis)
$ErrorActionPreference='Stop'
$Root=(Resolve-Path $Root).Path
$dir=(New-Item -ItemType Directory -Force $Dest).FullName
if(Test-Path -LiteralPath "$Root/assets/Orchester.epc"){
    New-Item -ItemType Directory -Force "$dir/assets" | Out-Null
    Copy-Item -LiteralPath "$Root/assets/Orchester.epc" -Destination "$dir/assets/Orchester.epc" -Force
}
$env:PATH="$KR\toolchain\bin;$env:PATH"
[string[]]$flags=if ($Basis) { @('-DBASIS') } else {@('-Wall','-Wextra','-Werror')}
if(!$Basis){Copy-Item "$Root/KR_BUILD/EPostTatarus.dll" -Destination $dir -Force}
$exe=Join-Path $dir 'Praxis.exe'
& "$KR/toolchain/bin/g++.exe" -std=c++20 @flags "-I$Root" "-I$Root/KR_BUILD" "-I$KR/toolchain/include" "$PSScriptRoot/praxis.cpp" "$Root/KR_BUILD/rust_module/target/release/libkr_rust.a" "-L$KR/toolchain/lib" -lSDL3 -lgdi32 -luser32 -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -lwinmm -lws2_32 -luserenv -lbcrypt -lntdll -o $exe
if($LASTEXITCODE){throw 'Vergleichsbilder'}
$p=Start-Process $exe -WorkingDirectory $dir -WindowStyle Hidden -PassThru -Wait
if ($p.ExitCode){throw 'Praxisprobe fehlgeschlagen'}
Remove-Item -LiteralPath $exe
