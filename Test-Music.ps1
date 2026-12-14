# Exercise the packaged recordings with private copies and the normal x86 build.
[CmdletBinding()]
param([string]$Archive = "$PSScriptRoot/archives/HQMUSIC.zip")
$ErrorActionPreference = 'Stop'
if ($env:VSCMD_ARG_TGT_ARCH -ne 'x86') { throw 'Use the x86 Visual Studio developer prompt.' }
$stage = Join-Path $PSScriptRoot ('build/music-test-' + [guid]::NewGuid())
if (!$PSBoundParameters.ContainsKey('Archive')) { $Archive = & "$PSScriptRoot/Join-Music.ps1" }
Expand-Archive -LiteralPath $Archive -DestinationPath $stage
Push-Location "$PSScriptRoot/steam/midi"
try {
    Copy-Item build/test.exe $stage
    & cl /nologo /EHsc /std:c++17 /MT /O2 /Fo:build/cache_test.obj cache_test.cpp "/Fe:$stage/cache_test.exe" winmm.lib
    if ($LASTEXITCODE) { throw 'Music cache test compilation failed' }
    & "$stage/cache_test.exe"
    if ($LASTEXITCODE) { throw 'Music cache test failed' }
    & "$stage/test.exe" --recordings
    if ($LASTEXITCODE) { throw 'Score playback test failed' }
} finally {
    Pop-Location
}
