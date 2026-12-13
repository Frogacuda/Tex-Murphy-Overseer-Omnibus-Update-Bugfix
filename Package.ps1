# Produce a drop-in archive. No writes to a Steam installation.
[CmdletBinding()]
param([string]$Destination = "$PSScriptRoot/out")
$ErrorActionPreference = 'Stop'
$bin = "$PSScriptRoot/steam/render/build"
$exe = "$bin/Overseer.Current.exe"
if ((Get-FileHash $exe).Hash -ne (Get-Content "$bin/tested.sha256" -Raw).Trim()) {
    throw 'Executable changed. Run Build.ps1 again.'
}
& node "$PSScriptRoot/steam/render/audit-runtime.cjs" $exe
if ($LASTEXITCODE) { throw 'Runtime audit failed' }
$archive = "$bin/ffmpeg-7.1.6.tar.xz"
if ((Get-FileHash $archive).Hash -ne 'D1406DEA139DBA8B99409D78222272FE25FE30CC5DAD7E11C70874F45E4ED17F') {
    throw 'Unexpected FFmpeg source archive'
}
$dest = [IO.Directory]::CreateDirectory($Destination).FullName
$zip = Join-Path $dest 'Overseer-Windows-1.0.zip'
if (Test-Path -LiteralPath $zip) { throw 'Package exists. Choose a new destination.' }
$stage = Join-Path $PSScriptRoot ('build/package-' + [guid]::NewGuid())
$source = Join-Path $stage 'FFmpeg-Source'
$null = [IO.Directory]::CreateDirectory($source)
Copy-Item -LiteralPath $exe -Destination "$stage/OVERSEER.EXE"
Copy-Item -LiteralPath "$PSScriptRoot/distribution/OVERSEER.EXE.manifest","$PSScriptRoot/distribution/Overseer-Readme.txt" -Destination $stage
foreach ($file in 'avcodec-61.dll','avutil-59.dll','avformat-61.dll','swresample-5.dll','OVPlay-FFmpeg.txt','OVPlay-LGPL.txt') {
    Copy-Item -LiteralPath "$bin/$file" -Destination $stage
}
Copy-Item -LiteralPath $archive,"$PSScriptRoot/steam/render/ffbuild.sh" -Destination $source
$files = Get-ChildItem -LiteralPath $stage -File -Recurse | Sort-Object FullName
$files | ForEach-Object {
    $name = [IO.Path]::GetRelativePath($stage,$_.FullName).Replace('\','/')
    (Get-FileHash -LiteralPath $_.FullName).Hash + '  ' + $name
} | Set-Content "$stage/Overseer-SHA256.txt" -Encoding ascii
[IO.Compression.ZipFile]::CreateFromDirectory($stage, $zip)
$check = "$stage-check"
[IO.Compression.ZipFile]::ExtractToDirectory($zip, $check)
foreach ($item in (Get-ChildItem -LiteralPath $stage -Recurse -File)) {
    $copy = Join-Path $check ([IO.Path]::GetRelativePath($stage,$item.FullName))
    if ((Get-FileHash -LiteralPath $item.FullName).Hash -ne (Get-FileHash -LiteralPath $copy).Hash) {
        throw "Package mismatch $copy"
    }
}
$hash = (Get-FileHash -LiteralPath $zip).Hash
"$hash  Overseer-Windows-1.0.zip" | Set-Content "$zip.sha256" -Encoding ascii
Write-Output "Verified $zip ($hash)"
