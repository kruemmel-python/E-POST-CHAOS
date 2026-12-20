[CmdletBinding()]
param([Parameter(Mandatory)][string]$Datei,[Parameter(Mandatory)][ValidateRange(1,150)][int]$Titel,
      [ValidateRange(1,4)][int]$Profil=1,[string]$Ziel="$env:APPDATA\KR\EPostChaos",[switch]$Ersetzen)
$ErrorActionPreference='Stop'
$source=Get-Item -LiteralPath $Datei
if($source.Extension -notin '.wav','.ogg','.mp3'){throw 'Nur WAV, OGG und MP3 werden akzeptiert.'}
$tool=(Get-Command ffmpeg.exe -CommandType Application -ErrorAction Stop | Select-Object -First 1).Source
if($Profil -gt 1){$Ziel=Join-Path $Ziel "Profil-$Profil"}
$folder=[IO.Directory]::CreateDirectory((Join-Path $Ziel Musik)).FullName
$output=Join-Path $folder "$Titel.pcm"
if((Test-Path -LiteralPath $output) -and !$Ersetzen){throw 'Titel bereits belegt. Mit -Ersetzen austauschen.'}
$tmp=Join-Path $folder ([guid]::NewGuid().ToString()+'.pcm')
try {
    & $tool -nostdin -loglevel error -protocol_whitelist file -i $source.FullName -map 0:a:0 -vn -t 600 -ar 44100 -ac 2 -f s16le $tmp
    if($LASTEXITCODE -or (Get-Item -LiteralPath $tmp).Length -lt 17640){throw 'Kein lesbares Musiksignal ab 100 ms.'}
    if(Test-Path -LiteralPath $output){[IO.File]::Replace($tmp,$output,$output+'.bak')}
    else{[IO.File]::Move($tmp,$output)}
    Write-Output "Jukebox $Titel • $output"
}finally{if(Test-Path -LiteralPath $tmp){Remove-Item -LiteralPath $tmp}}
