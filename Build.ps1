# Run in PowerShell 7 with an x86 Visual Studio developer environment.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$GameDir,
    [Parameter(Mandatory)][string]$InputRoot,
    [Parameter(Mandatory)][string]$Mpeg2,
    [Parameter(Mandatory)][string]$Ac3,
    [switch]$ReuseDvd
)
$ErrorActionPreference = 'Stop'
function Invoke-Checked([string]$Program) {
    & $Program @args
    if ($LASTEXITCODE) { throw "$Program failed ($LASTEXITCODE)" }
}
$game = (Resolve-Path -LiteralPath $GameDir).Path
$inputs = (Resolve-Path -LiteralPath $InputRoot).Path
$mpeg = (Resolve-Path -LiteralPath $Mpeg2).Path
$audio = (Resolve-Path -LiteralPath $Ac3).Path
$exe = Join-Path $game 'OVERSEER.EXE'
if ((Get-FileHash -LiteralPath $exe).Hash -ne '5635781F506E953B06DF0E28AAD2C810BB02D2D64470A158614CBED927E43CFC') {
    throw 'Build input must be the unmodified Steam executable.'
}
if ($env:VSCMD_ARG_TGT_ARCH -ne 'x86') { throw 'Use the x86 Visual Studio developer prompt.' }
Push-Location $PSScriptRoot
try {
    & ./steam/Verify-Steam.ps1 -SteamExe $exe -InputRoot $inputs -ReuseDvd:$ReuseDvd
    Set-Location steam/audio
    Invoke-Checked ./build.cmd
    Invoke-Checked node fixtures.cjs "$game/DATA/SOUND" build/cue.pcm
    Invoke-Checked ./build/AudioTests.exe --cue build/cue.pcm
    Set-Location ../midi
    Invoke-Checked ./build.cmd
    Invoke-Checked node fixtures.cjs $game build/scores
    Invoke-Checked ./build/test.exe
    Set-Location ../render
    Invoke-Checked ./build.cmd
    & ./native/Build-Native.ps1 -GameDir $game -Mpeg2 $mpeg -Ac3 $audio
} finally {
    Pop-Location
}
