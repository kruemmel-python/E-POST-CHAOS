#requires -Version 7.0
param(
    [string]$KR='H:\KR-Compiler\release-stage-v4.3.2\KR-Compiler-Windows-x64-v4.3.2',
    [string]$Projekt=(Split-Path -Parent $PSScriptRoot),
    [string]$Ausgabe=(Join-Path ([System.IO.Path]::GetTempPath()) "EPostChaos-Figuren-110"),
    [switch]$Balance,
    [ValidateRange(1,1000000000)][int]$Seed=1627000
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath $Projekt).Path
$dir=(New-Item -ItemType Directory -Force -Path (Join-Path $Ausgabe ([guid]::NewGuid().ToString('N')))).FullName
Write-Output $dir
if (!(Test-Path -LiteralPath "$root/KR_BUILD/kr_cpp.cpp")) {throw 'Zuerst Bauen.ps1 ausführen'}
Copy-Item -LiteralPath "$KR/toolchain/bin/SDL3.dll" -Destination $dir
$env:PATH="$KR/toolchain/bin;$env:PATH"
Push-Location $dir
try {
    foreach ($job in 'figurenprobe','figuren110','schicht','matrix','atelierprobe') {
        & "$PSScriptRoot/Kern.ps1" -KR $KR -Root $root -Out $dir -Job $job
        & "$dir/$job.exe" 2>&1 | Tee-Object -FilePath "$dir/$job.log"
        if ($LASTEXITCODE) {throw "Fehler in $job, Code $LASTEXITCODE"}
    }
    if ($Balance) {
        # Every pair on each of six original maps at each level, then swap seats.
        $jobs=foreach ($j in 0..59) {
            for ($a=0;$a -lt 32;$a++) {
                for ($b=$a+1;$b -lt 33;$b++) {
                    $s=$Seed+1013*$j+389*$a+13*$b
                    "clean $s $($j%6) $([Math]::Floor($j/6)) 0 $a $b -1 -1 0 0"
                    "clean $s $($j%6) $([Math]::Floor($j/6)) 0 $b $a -1 -1 0 0"
                }
            }
        }
        $jobs | Set-Content -LiteralPath "$dir/Auftraege.txt" -Encoding ascii
        & "$dir/matrix.exe" "$dir/Auftraege.txt" "$dir/Duelle.csv"
        if ($LASTEXITCODE) {throw 'Matrix fehlgeschlagen'}
        $games=Import-Csv -LiteralPath "$dir/Duelle.csv"
        if ($games.Count -ne 63360) {throw "Unvollständige Reihe mit $($games.Count) Duellen"}
        $wins=[int[]]::new(33)
        $draws=[int[]]::new(33)
        $counts=[int[]]::new(33)
        $i=0
        foreach ($g in $games) {
            $id="$($g.series) $($g.seed) $($g.arena) $($g.level) $($g.mission) $($g.a) $($g.b) $($g.c) $($g.d) $($g.group) $($g.rotation)"
            if ($id -ne $jobs[$i] -or $g.timeout -ne '0' -or $g.w -notin '-1','0','1') {throw "Fehler in Duell $i"}
            $a=[int]$g.a
            $b=[int]$g.b
            $counts[$a]++
            $counts[$b]++
            if ($g.w -eq '-1') {$draws[$a]++;$draws[$b]++}
            elseif ($g.w -eq '0') {$wins[$a]++}
            else {$wins[$b]++}
            $i++
        }
        $result=foreach ($k in 0..32) {
            [PSCustomObject]@{ID=$k;Spiele=$counts[$k];Siege=$wins[$k];Unentschieden=$draws[$k];SiegProzent=[Math]::Round(100*$wins[$k]/$counts[$k],2)}
        }
        $result | Export-Csv -LiteralPath "$dir/Bilanz.csv" -NoTypeInformation
        $result | Format-Table
        $pairings=foreach ($series in 'duels','clean') {
            foreach ($m in 0..5) {
                foreach ($d in 0..9) {
                    foreach ($s in 820001..820020) {
                        "$series $s $m $d 0 1 5 -1 -1 0 0"
                        "$series $s $m $d 0 5 1 -1 -1 0 0"
                    }
                }
            }
        }
        $pairings | Set-Content -LiteralPath "$dir/Rita.txt" -Encoding ascii
        & "$dir/matrix.exe" "$dir/Rita.txt" "$dir/Rita.csv"
        if ($LASTEXITCODE) {throw 'Rita gegen Torsten fehlgeschlagen'}
        $rita=Import-Csv -LiteralPath "$dir/Rita.csv"
        if ($rita.Count -ne 4800) {throw 'Unvollständige Paarprüfung'}
        foreach ($series in 'duels','clean') {
            $games=0
            $victories=0
            foreach ($game in $rita) {
                if ($game.series -ne $series) {continue}
                if ($game.timeout -ne '0' -or $game.w -notin '-1','0','1') {throw 'Ungültiges Paarergebnis'}
                $games++
                if (($game.w -eq '0' -and $game.a -eq '5') -or ($game.w -eq '1' -and $game.b -eq '5')) {$victories++}
            }
            if ($games -ne 2400) {throw 'Unvollständige Teilprüfung'}
            Write-Output "Rita gegen Torsten ($series)  $victories Siege in $games Duellen"
        }
    }
} finally {
    Pop-Location
}
