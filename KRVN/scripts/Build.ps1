param([Parameter(Mandatory)][string]$KR,[Parameter(Mandatory)][string]$Out,[string]$Work='H:/KRVN_Work',[switch]$Linux,[switch]$ClientOnly)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$KR=(Resolve-Path $KR).Path
$Out=(New-Item -ItemType Directory -Force $Out).FullName
$stage=(New-Item -ItemType Directory -Force "$Work/stage-$([guid]::NewGuid().ToString('N'))").FullName
$before=@{}
Get-ChildItem Env: | ForEach-Object {$before[$_.Name]=$_.Value}
function Assert-Built([string]$step){if($LASTEXITCODE){throw "$step ($LASTEXITCODE)"}}
Push-Location $root
try {
New-Item -ItemType Directory -Force "$Work/tmp","$Work/profile"|Out-Null
$env:PATH="$KR/toolchain/bin;$env:PATH"
$env:TEMP=$env:TMP=$env:TMPDIR="$Work/tmp"
$env:HOME=$env:USERPROFILE="$Work/profile"
$env:APPDATA=$env:LOCALAPPDATA="$Work/data"
$env:CARGO_HOME="$Work/cargo"
$env:JAVA_TOOL_OPTIONS="-Djava.io.tmpdir=$Work/tmp -Duser.home=$Work/profile"
$env:ZIG_GLOBAL_CACHE_DIR="$Work/zig"
$env:ZIG_LOCAL_CACHE_DIR="$Work/ziglocal"
$env:GOENV='off'
$env:GOCACHE="$Work/go-cache"
$env:GOPATH="$Work/go"
$env:GOTOOLCHAIN='local'
$env:GOPROXY='off'
$env:GOFLAGS='-buildvcs=false'
$env:RUSTFLAGS='-D warnings'
$env:CGO_ENABLED='1'
$env:GOARCH='amd64'
$env:GOOS='windows'
$env:CC='gcc'
$target='WINDOWS'
$ext='.exe'
$lib='KRVN.dll'
$core='KrvnBrokerCore.dll'
$link='-luserenv -lws2_32 -lbcrypt -lntdll -static-libgcc'
$triple='x86_64-pc-windows-gnu'
if($Linux){
 $env:GOOS='linux'
 $target='LINUX'
 $ext=''
 $lib='libkrvn.so'
 $core='libkrvnbroker.so'
 $link='-ldl -lpthread -lm'
 $triple='x86_64-unknown-linux-gnu'
 $zig=(Get-ChildItem "$KR/toolchain/zig" -Filter zig.exe -Recurse|Select-Object -First 1).FullName.Replace('\','/')
 $env:CC='"'+$zig+'" cc -target x86_64-linux-gnu'
}
& "$KR/toolchain/rust/bin/rustc.exe" --target $triple -D warnings --crate-type staticlib -O protocol/codec.rs -o "$stage/libcodec.a"
Assert-Built 'Rust'
$env:CGO_LDFLAGS='"-L'+$stage.Replace('\','/')+'" -lcodec '+$link
go build -buildmode=c-shared -o "$stage/$lib" ./api
Assert-Built 'Go client'
Copy-Item "$stage/$lib" $Out -Force
Remove-Item Env:CGO_LDFLAGS
if(!$ClientOnly){
 go build -tags krvnshared -buildmode=c-shared -o "$stage/$core" ./broker
 Assert-Built 'Go broker'
 Copy-Item "$stage/$core" $Out -Force
 foreach($entry in 'Broker','Example'){
  $src=if($entry -eq 'Broker'){'broker'}else{'examples'}
  $dir=(New-Item -ItemType Directory -Force "$stage/$entry").FullName
  Copy-Item "$src/main.kr.in" "$dir/main.kr"; Copy-Item "$src/*.krproject","api/krvn.h","api/krvn.hpp" $dir
  Push-Location $KR
  try{
   & "$KR/runtime/jdk/bin/java.exe" -cp "$KR/dist/KR-Compiler-IDE.jar" kr.compile.KrCliMain $dir $target
   Assert-Built "KR $entry"
  }finally{Pop-Location}
  & "$KR/toolchain/bin/g++.exe" -Wall -Wextra -Werror -fsyntax-only -std=c++20 "-I$dir" "$dir/KR_BUILD/kr_cpp.cpp"
  Assert-Built 'C++'
  $art=@(Get-ChildItem "$dir/KR_BUILD" -File|Where-Object {$_.Name -match ('^krvn'+$entry+'-[a-z0-9]+'+[regex]::Escape($ext)+'$')})
  if($art.Count -ne 1){throw "Missing KR binary $entry"}
  Copy-Item $art[0].FullName "$Out/Krvn$entry$ext" -Force
 }
}
}finally{
 Pop-Location
 foreach($name in 'PATH','TMP','TEMP','TMPDIR','HOME','USERPROFILE','APPDATA','LOCALAPPDATA','CARGO_HOME','JAVA_TOOL_OPTIONS','ZIG_GLOBAL_CACHE_DIR','ZIG_LOCAL_CACHE_DIR','GOENV','GOCACHE','GOPATH','GOTOOLCHAIN','GOPROXY','GOFLAGS','RUSTFLAGS','CGO_ENABLED','GOARCH','GOOS','CC','CGO_LDFLAGS'){
  [Environment]::SetEnvironmentVariable($name,$before[$name],'Process')
 }
}
