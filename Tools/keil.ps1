# Drives Keil uVision from the terminal / VS Code tasks.
#   keil.ps1 build board      rebuild for the real board
#   keil.ps1 build emulator   rebuild for the LandTiger emulator (SIMULATOR defined)
#   keil.ps1 flash            rebuild for the board and download it
#   keil.ps1 debug emulator   rebuild and open uVision already in debug
# uVision is searched in $env:KEIL_UV4, then in the default install folders.

param(
    [Parameter(Mandatory)][ValidateSet('build', 'flash', 'debug')][string]$Action,
    [ValidateSet('board', 'emulator')][string]$Target = 'board'
)
$ErrorActionPreference = 'Stop'

$uv4 = @($env:KEIL_UV4, "$env:LOCALAPPDATA\Keil_v5\UV4\UV4.exe", 'C:\Keil_v5\UV4\UV4.exe') |
    Where-Object { $_ -and (Test-Path $_) } | Select-Object -First 1
if (-not $uv4) {
    Write-Host 'ERROR: UV4.exe not found. Install Keil MDK or set KEIL_UV4 to its full path.'
    exit 1
}
if ($Action -eq 'flash' -and $Target -ne 'board') {
    Write-Host 'ERROR: only the board can be flashed.'
    exit 1
}

$project = (Resolve-Path "$PSScriptRoot\..\sample.uvprojx").Path
$name = @{ board = 'LandTiget_LPC1768 (release)'; emulator = 'SW_Debug' }[$Target]
$log = Join-Path $env:TEMP 'landtiger_keil.log'

function Invoke-Uv4([string]$Switch) {
    Remove-Item $log -ErrorAction SilentlyContinue
    $p = Start-Process $uv4 -ArgumentList "$Switch `"$project`" -t `"$name`" -j0 -o `"$log`"" -Wait -PassThru
    if (Test-Path $log) { Get-Content $log | Write-Host }
    # 0 = ok, 1 = only warnings, 2 or more = errors
    if ($p.ExitCode -gt 1) {
        Write-Host "ERROR: uVision exit code $($p.ExitCode)"
        exit $p.ExitCode
    }
}

# Always a full rebuild (-r)
Invoke-Uv4 '-r'
if ($Action -eq 'flash') { Invoke-Uv4 '-f' }
if ($Action -eq 'debug') { Start-Process $uv4 -ArgumentList "-d `"$project`" -t `"$name`"" }
exit 0
