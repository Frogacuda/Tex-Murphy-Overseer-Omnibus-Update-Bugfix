# Package a specific tested build. Never select a build by timestamp.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$BuildDir,
    [Parameter(Mandatory)][string]$Destination
)
$ErrorActionPreference = 'Stop'
$build = (Resolve-Path -LiteralPath $BuildDir).Path
$dest = [IO.Directory]::CreateDirectory($ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Destination)).FullName
$zip = Join-Path $dest 'Overseer-Omnibus-Fix.zip'
if (Test-Path -LiteralPath $zip) { throw "Already exists: $zip" }
$names = 'Overseer-Omnibus-Fix.exe','Changes.txt','MPEG2-LICENSE.txt',
         'MPEG2-NOTICE.txt','AC3-LICENSE.txt','Overseer-Readme.txt'
$expected = @(Get-Content -LiteralPath "$build/tested.sha256")
function Test-Contents([string]$Folder) {
    $files = @(Get-ChildItem -LiteralPath $Folder -Force)
    if (Compare-Object $names $files.Name) { throw "Unexpected contents in $Folder" }
    $hashes = foreach ($name in $names) {
        "$((Get-FileHash -LiteralPath "$Folder/$name").Hash)  $name"
    }
    if (Compare-Object $expected $hashes) { throw "Build changed in $Folder" }
}
Test-Contents "$build/candidate"
# Compare the tested files so archived builds can be packaged independently.
$guide = Get-Content -LiteralPath "$build/candidate/Overseer-Readme.txt" -TotalCount 2
$notice = Get-Content -LiteralPath "$build/candidate/Changes.txt" -TotalCount 1
if ($guide[1] -notmatch '^Omnibus Fix (v[0-9]+) for Windows$') {
    throw 'Missing release version in the player guide.'
}
$version = $Matches[1]
if ($notice -ne "Overseer Omnibus $version decoder notices") {
    throw "Decoder notices do not match the player guide ($version)."
}
& node "$PSScriptRoot/steam/render/audit-runtime.cjs" "$build/candidate/Overseer-Omnibus-Fix.exe"
if ($LASTEXITCODE) { throw 'Runtime audit failed' }
$stage = [IO.Directory]::CreateDirectory("$build/package-$([guid]::NewGuid())").FullName
[IO.Compression.ZipFile]::CreateFromDirectory("$build/candidate","$stage/package.zip")
Expand-Archive -LiteralPath "$stage/package.zip" -DestinationPath "$stage/verify"
Test-Contents "$stage/verify"
[IO.File]::Copy("$stage/package.zip",$zip)
"$((Get-FileHash $zip).Hash)  Overseer-Omnibus-Fix.zip" | Set-Content "$zip.sha256" -Encoding ascii
Write-Output "Verified $zip"
