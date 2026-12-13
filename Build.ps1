# Run in PowerShell 7 with an x86 Visual Studio developer environment.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$GameDir,
    [Parameter(Mandatory)][string]$InputRoot,
    [switch]$ReuseDvd,
    [switch]$FullMovies
)
$ErrorActionPreference = 'Stop'
function Invoke-Checked([string]$Program) {
    & $Program @args
    if ($LASTEXITCODE) { throw "$Program failed ($LASTEXITCODE)" }
}
$game = (Resolve-Path -LiteralPath $GameDir).Path
$inputs = (Resolve-Path -LiteralPath $InputRoot).Path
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
    Invoke-Checked node link.cjs $exe
    Invoke-Checked node audit-runtime.cjs
    Invoke-Checked ./build/RenderTest.exe "$game/DATA"
    Invoke-Checked ./build/AdapterTest.exe "$game/DATA"
    Invoke-Checked ./build/MovieTest.exe "$game/DATA/ACCELOGO.VOB"
    $clips = 'ACCELOGO.VOB','C01/C01.022','C26/C26.000','C26/C26.002','C36/C36.000','C44/C44.000',
        'C47/C47.000','C47/C47.032','C47/C47.033','C51/C51.000','C51/C51.001','C51/C51.002',
        'C51/C51.006','C54/C54.000','R17/R17.029' | ForEach-Object { Join-Path "$game/DATA" $_ }
    Invoke-Checked ./build/MovieTest.exe --audio "$game/DATA/C01/C01.000" @clips
    if ($FullMovies) { Invoke-Checked ./build/MovieTest.exe $game movie-fields.csv all }
    (Get-FileHash build/Overseer.Current.exe).Hash | Set-Content build/tested.sha256 -Encoding ascii
} finally {
    Pop-Location
}
