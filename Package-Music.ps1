# Package the optional recordings independently of the executable update.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Source,
    [Parameter(Mandatory)][string]$Destination
)
$ErrorActionPreference = 'Stop'
$dest = [IO.Directory]::CreateDirectory($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Destination)).FullName
$zip = Join-Path $dest 'HQMUSIC.zip'
if (Test-Path -LiteralPath $zip) { throw "Already exists: $zip" }
$stage = Join-Path $PSScriptRoot ('build/music-' + [guid]::NewGuid())
$dir = [IO.Directory]::CreateDirectory("$stage/DATA/HQMUSIC").FullName
foreach ($name in 'ALCATRAZ','ANASAZI','BAKSRCH','GIDEON','LABSRCH','LAWORDER','PITHEME1','PITHEME2') {
    Copy-Item -LiteralPath "$Source/$name.flac" -Destination $dir
}
Copy-Item -LiteralPath "$Source/CC-BY-4.0.txt" -Destination $dir
Copy-Item -LiteralPath "$PSScriptRoot/Recorded-Music.md" -Destination "$dir/Readme.md"
[IO.Compression.ZipFile]::CreateFromDirectory($stage, $zip, [IO.Compression.CompressionLevel]::NoCompression, $false)
[IO.Compression.ZipFile]::ExtractToDirectory($zip,"$stage/verify")
foreach ($file in Get-ChildItem -LiteralPath $dir -File) {
    $copy = "$stage/verify/DATA/HQMUSIC/$($file.Name)"
    if ((Get-FileHash $file.FullName).Hash -ne (Get-FileHash $copy).Hash) { throw "Package mismatch: $copy" }
}
"$((Get-FileHash $zip).Hash)  HQMUSIC.zip" | Set-Content "$zip.sha256" -Encoding ascii
Write-Output "Verified $zip"
