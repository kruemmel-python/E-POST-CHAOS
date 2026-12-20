param(
    [string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
    [string]$Stimme='Microsoft Hedda Desktop',
    [string]$Ausgabe=(Join-Path $PSScriptRoot '../tmp/sprachprobe')
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot/..").Path
$dir=(New-Item -ItemType Directory -Force -Path (Join-Path $Ausgabe ([guid]::NewGuid().ToString('N')))).FullName
$env:PATH="$KR/toolchain/bin;$env:PATH"
& "$KR/toolchain/bin/g++.exe" -std=c++20 -Wall -Wextra -Werror "-I$root" "-I$KR/toolchain/include" "$PSScriptRoot/sprach150.cpp" "-L$KR/toolchain/lib" -lSDL3 -lole32 -loleaut32 -luuid -o "$dir/sprach150.exe"
if($LASTEXITCODE){throw 'Sprachtest konnte nicht gebaut werden'}
Add-Type -AssemblyName System.Speech
$synth=[System.Speech.Synthesis.SpeechSynthesizer]::new()
try {
    $synth.SelectVoice($Stimme)
    $fmt=[System.Speech.AudioFormat.SpeechAudioFormatInfo]::new(16000,'Sixteen','Mono')
    $paths=foreach($word in @('bereit','warten','lauter','leiser','stumm','Untertitel')){
        $path=Join-Path $dir "$word.pcm"
        $stream=[IO.File]::Create($path)
        try {
            $synth.SetOutputToAudioStream($stream,$fmt)
            $synth.Speak("Post $word")
            $synth.SetOutputToNull()
        } finally { $stream.Dispose() }
        $path
    }
} finally { $synth.Dispose() }
& "$dir/sprach150.exe" @paths
if($LASTEXITCODE){throw "Spracherkennung fehlgeschlagen. Siehe $dir"}
