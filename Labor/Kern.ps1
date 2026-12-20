param([string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2', [string]$Root="$PSScriptRoot\..",[string]$Out="$PSScriptRoot\..\tmp\labor",[string]$Job='probe',[switch]$Basis)
$ErrorActionPreference='Stop'
$Root=(Resolve-Path $Root).Path
$Out=(New-Item -ItemType Directory -Force $Out).FullName
if(Test-Path -LiteralPath "$Root/assets/Orchester.epc"){
    New-Item -ItemType Directory -Force "$Out/assets" | Out-Null
    Copy-Item -LiteralPath "$Root/assets/Orchester.epc" -Destination "$Out/assets/Orchester.epc" -Force
}
$env:PATH="$KR\toolchain\bin;$env:PATH"
$src=(Get-Content "$Root/KR_BUILD/kr_cpp.cpp" -Raw).Split('#include "spiel.hpp"',[StringSplitOptions]::None)[0]
if ($Basis) {
    $old=Get-Content "$Root/kampf.hpp" -Raw
    if(!$old.Contains('(frame+i*2)%period')){throw '0.7.0 nicht erkannt'}
    $old.Replace('(frame+i*2)%period','(frame+(historicPlan==2?0:historicPlan==1?(1-i)*2:i*2))%period') | Set-Content "$Out/kampf_alt.hpp" -Encoding utf8NoBOM
    $src=$src.Replace('#include "kampf.hpp"',"int historicPlan=0;"+[Environment]::NewLine+'#include "kampf_alt.hpp"')
}
$src + 'void tone(float,float,float,float){}' | Set-Content "$Out/core.inc" -Encoding utf8NoBOM
[string[]]$flags=if ($Basis) { @('-DBASIS') } elseif($Job -in 'gegenprobe','tief','weste') {@('-Wall','-Wextra','-Werror')} else {@('-Wall','-Wextra','-Werror','-DEPOST_LAB')}
$cpp="$PSScriptRoot/$Job.cpp"
if($Job -eq 'originalinputs'){
    # The historic driver is kept verbatim. Only the core include is redirected.
    $driver=Get-Content -Raw -Encoding utf8 -LiteralPath "$Out/inputs.cpp"
    if(!$driver.StartsWith('#include "core.hpp"')){throw 'Fremder Eingabeadapter'}
    $cpp="$Out/originalinputs.cpp"
    $driver.Replace('#include "core.hpp"','#include "core.inc"') | Set-Content -LiteralPath $cpp -Encoding utf8NoBOM
}
$optimization=if($Job -in 'Manager153','studio140','sicherung150','control151','moral151','modi150UI','studio150','betrieb110'){'-O0'}else{'-O3'}
if($Job -in 'studio140','sicherung150','control151','moral151','modi150UI','studio150'){Copy-Item "$Root/KR_BUILD/EPostTatarus.dll" -Destination $Out -Force}
& "$KR/toolchain/bin/g++.exe" -std=c++20 $optimization @flags "-I$Root" "-I$Out" "-I$Root/KR_BUILD" "-I$KR/toolchain/include" $cpp "$Root/KR_BUILD/rust_module/target/release/libkr_rust.a" "-L$KR/toolchain/lib" -lSDL3 -lgdi32 -luser32 -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -lwinmm -lws2_32 -luserenv -lbcrypt -lntdll -o "$Out/$Job.exe"
if ($LASTEXITCODE) {throw 'Laborbuild'}

