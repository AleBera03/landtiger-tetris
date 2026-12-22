# Compiles the audio code of the project for the PC and writes the songs as .wav
# in Tools/audio_preview/out. Needs gcc in the PATH.

param([switch]$Play)
$ErrorActionPreference = 'Stop'
$src = Resolve-Path "$PSScriptRoot/../../Source"
$out = New-Item -ItemType Directory -Force "$PSScriptRoot/out"

gcc -std=gnu11 -Wall -O1 "-I$PSScriptRoot/stub" "-I$src" "-I$src/timer" `
    "$PSScriptRoot/preview.c" "$src/music/music.c" "$src/music/songs.c" "$src/timer/lib_timer.c" "$src/timer/IRQ_timer.c" `
    -o "$out/preview.exe"
if ($LASTEXITCODE -ne 0) { exit 1 }

Push-Location $out
try { ./preview.exe; $code = $LASTEXITCODE } finally { Pop-Location }
if ($Play -and $code -eq 0) { Invoke-Item "$out/background_with_effects.wav" }
exit $code
