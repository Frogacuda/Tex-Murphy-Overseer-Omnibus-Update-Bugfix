# Build a private native playback candidate from verified game code and compiled shaders.
[CmdletBinding()]
param([Parameter(Mandatory)][string]$GameDir,[Parameter(Mandatory)][string]$Mpeg2,[Parameter(Mandatory)][string]$Ac3)
$ErrorActionPreference='Stop'
if($env:VSCMD_ARG_TGT_ARCH -ne 'x86'){throw 'Use the x86 Visual Studio developer prompt.'}
$game=(Resolve-Path -LiteralPath $GameDir).Path
$root=(Resolve-Path "$PSScriptRoot/../../..").Path
$stage=Join-Path $root ('build/native-'+[guid]::NewGuid())
New-Item -ItemType Directory $stage |Out-Null
Write-Host "Build directory $stage"
function Export-Codec([string]$Source,[string]$Revision,[string]$Name){
 if((git -C $Source rev-parse HEAD) -ne $Revision){throw "Wrong revision for $Name"}
 $archive=Join-Path $stage "$Name.zip"
 git -C $Source archive --format=zip --output=$archive $Revision
 if($LASTEXITCODE){throw "Cannot export $Name"}
 Expand-Archive -LiteralPath $archive -DestinationPath (Join-Path $stage $Name)
}
Export-Codec $Mpeg2 '57a679f1e252b2c1f97e32dcdea968837b68aa73' ittiam
Export-Codec $Ac3 'b0fc07e0acf674f38d3d90accd1089c6b19b5e32' ac3
Get-ChildItem $PSScriptRoot -File | Copy-Item -Destination $stage
Push-Location $stage
try{
 ./prepare.ps1
 ./mkapi.ps1
 ./patch.ps1
 ./window.ps1
 if(!(Select-String -Path recovered.c -SimpleMatch 'fill_gap(ps_dec,u4_slice_vertical_position)')){throw 'Recovery patch failed'}
 if(!(Select-String -Path audio-v2/decoder/AC3Imdct.h -SimpleMatch '4.0f * i * (256 - i)')){throw 'AC-3 window patch failed'}
 New-Item -ItemType Directory native|Out-Null
 & ./integrate.cmd $game
 if($LASTEXITCODE){throw 'Native link failed'}
 foreach($test in 'RenderTest','AdapterTest'){
   & "./native/build/$test.exe" "$game/DATA"
   if($LASTEXITCODE){throw "$test failed"}
 }
 & ./native/build/ThreadTest.exe "$game/DATA/C01/C01.000"
 if($LASTEXITCODE){throw 'Buffered playback test failed'}
 & ./Inventory.ps1 -GameDir $game
 $out=Join-Path $stage candidate
 New-Item -ItemType Directory $out |Out-Null
 $program='Overseer-Omnibus-Fix.exe'
 Copy-Item native/build/Overseer.Current.exe "$out/$program"

 Copy-Item ittiam/LICENSE "$out/MPEG2-LICENSE.txt"
 Copy-Item ittiam/NOTICE "$out/MPEG2-NOTICE.txt"
 Copy-Item ac3/LICENSE "$out/AC3-LICENSE.txt"

 Copy-Item Changes.txt $out
 Copy-Item "$root/distribution/Overseer-Readme.txt" $out
 Get-ChildItem $out -File | Sort-Object Name | ForEach-Object {
     "$((Get-FileHash $_.FullName).Hash)  $($_.Name)"
 } | Set-Content "$stage/tested.sha256" -Encoding ascii
 Write-Host "Verified build $stage"
}finally{Pop-Location}
