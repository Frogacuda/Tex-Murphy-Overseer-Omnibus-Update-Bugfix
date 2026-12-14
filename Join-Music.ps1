# Reassemble the private sample pack without modifying its ZIP contents.
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$zip = Join-Path $PSScriptRoot 'archives/HQMUSIC.zip'
$expected = ((Get-Content -LiteralPath "$zip.sha256" -First 1) -split '\s+')[0]
if (Test-Path -LiteralPath $zip) {
    if ((Get-FileHash -LiteralPath $zip -Algorithm SHA256).Hash -ne $expected) {
        throw "Existing music ZIP has a different checksum. Move it aside before rebuilding."
    }
    return $zip
}
$temp = "$zip.$([guid]::NewGuid()).tmp"
try {
    $output = [IO.File]::Open($temp, [IO.FileMode]::CreateNew, [IO.FileAccess]::Write)
    try {
        foreach ($part in '001','002','003') {
            $inputFile = [IO.File]::OpenRead("$zip.$part")
            try { $inputFile.CopyTo($output) } finally { $inputFile.Dispose() }
        }
    } finally { $output.Dispose() }
    if ((Get-FileHash -LiteralPath $temp -Algorithm SHA256).Hash -ne $expected) {
        throw 'Music archive checksum mismatch. Check all three parts.'
    }
    [IO.File]::Move($temp, $zip)
} finally {
    if ([IO.File]::Exists($temp)) { [IO.File]::Delete($temp) }
}
$zip
