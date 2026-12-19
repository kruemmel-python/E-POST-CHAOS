param([string]$KR,[string]$Root,[string]$Dest,[switch]$Basis)
$ErrorActionPreference='Stop'
$Root=(Resolve-Path $Root).Path
$dir=(New-Item -ItemType Directory -Force $Dest).FullName
$restore=$env:PATH
try{
$env:PATH="$KR\toolchain\bin;$env:PATH"
[string[]]$flags=if ($Basis) { @('-DBASIS') } else {@('-Wall','-Wextra','-Werror')}
$exe=Join-Path $dir 'Geraete.exe'
& "$KR/toolchain/bin/g++.exe" -std=c++20 @flags "-I$Root" "-I$Root/KR_BUILD" "-I$KR/toolchain/include" "$PSScriptRoot/geraete090.cpp" "$Root/KR_BUILD/rust_module/target/release/libkr_rust.a" "-L$KR/toolchain/lib" -lSDL3 -lgdi32 -luser32 -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -lwinmm -lws2_32 -luserenv -lbcrypt -lntdll -o $exe
if($LASTEXITCODE){throw 'Vergleichsbilder'}
$p=Start-Process $exe -WorkingDirectory $dir -WindowStyle Hidden -PassThru -Wait
if ($p.ExitCode){throw 'Geräteprobe fehlgeschlagen'}
Remove-Item -LiteralPath $exe

}finally{$env:PATH=$restore}
