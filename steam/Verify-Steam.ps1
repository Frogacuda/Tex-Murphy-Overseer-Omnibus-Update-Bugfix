param(
    [Parameter(Mandatory)][string]$SteamExe,
    [Parameter(Mandatory)][string]$InputRoot, [switch]$ReuseDvd
)
$ErrorActionPreference='Stop'
$SteamExe=(Resolve-Path -LiteralPath $SteamExe).Path
$root=(Resolve-Path -LiteralPath $InputRoot).Path
Push-Location $PSScriptRoot
try {
    $ml=Get-Command ml.exe -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Source -First 1
    if (!$ml) {
        $ml=& "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe" -latest -products '*' -find 'VC\Tools\MSVC\*\bin\Hostx64\x86\ml.exe' | Select-Object -First 1
    }
    if (!$ml) { throw 'Missing x86 MASM' }
    if (!$ReuseDvd) {
        & ./Collect-Dvd.ps1 -Root $root -OutDir "$PSScriptRoot/work"
    }
    & "$root/toolchains/vc42/CL.EXE" /nologo /c /Od /Ob1 /G5 /Gy /J /Oi SteamMedia.cpp
    if ($LASTEXITCODE) { throw 'VC++ compilation failed' }
    foreach ($source in 'SteamBridge.asm','SteamDelta.asm','SteamTables.asm') {
        & $ml /c /nologo /coff /Cx $source
        if ($LASTEXITCODE) { throw "Assembly failed for $source" }
    }
    & node verify.cjs $SteamExe --runtime
    if ($LASTEXITCODE) { throw 'Steam verification failed' }
} finally {
    Pop-Location
}
