param([string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',[string]$Out="$PSScriptRoot/../KR_BUILD",[switch]$Tests,[switch]$NurKern)
$ErrorActionPreference='Stop'
$env:PATH="$KR/toolchain/bin;$env:PATH"
$d=(New-Item $Out -ItemType Directory -Force).FullName
$obj=(New-Item "$d/TatarusObj" -ItemType Directory -Force).FullName
$src="$PSScriptRoot/Kern"
$flags=@('-std=c++20','-O2','-Wall','-Wextra','-Werror',"-I$src/include","-I$src/modules/tatarus_neurobiology","-I$src/modules/tatarus_organism")
$headers=(Get-ChildItem "$src" -Recurse -Filter *.hpp|Sort-Object LastWriteTimeUtc -Descending|Select-Object -First 1).LastWriteTimeUtc
$objs=foreach($path in Get-Content "$PSScriptRoot/Quellen.txt"){
 $file=Get-Item "$src/$path"
 $o="$obj/$($file.BaseName).obj"
 if(!(Test-Path $o) -or (Get-Item $o).LastWriteTimeUtc -lt $file.LastWriteTimeUtc -or (Get-Item $o).LastWriteTimeUtc -lt $headers){
    Write-Host $path
    & g++.exe @flags -c "$src/$path" -o $o
    if($LASTEXITCODE){throw $path}
 }
 $o
}
if(!$NurKern){
 & g++.exe @flags -shared -static -o "$d/EPostTatarus.dll" "$PSScriptRoot/Bruecke.cpp" @objs
 if($LASTEXITCODE){throw 'TATARUS DLL'}
}
if($Tests){
 foreach($test in 'nervus','tatarus_social_appraisal_tests'){
   & g++.exe @flags "$src/tests/$test.cpp" @objs -static -o "$obj/$test.exe"
   if($LASTEXITCODE){throw $test}
   Push-Location $obj
   try{& "./$test.exe";if($LASTEXITCODE){throw $test}}finally{Pop-Location}
 }
}
