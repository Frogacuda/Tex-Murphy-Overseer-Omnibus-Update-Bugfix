param([string]$Root=(Split-Path $PSScriptRoot),[Parameter(Mandatory)][string]$OutDir)
$ErrorActionPreference='Stop'
Import-Module "$PSScriptRoot/../legacy/RetailOverseer.psm1"
$iso=Join-Path $Root 'Tex Murphy - Overseer (USA).iso'
$image=Read-OverseerRetailImage $iso
[IO.Directory]::CreateDirectory($OutDir)|Out-Null
[IO.File]::WriteAllBytes((Join-Path $OutDir 'dvd.exe'),$image.Bytes)
$bodies=[Collections.Generic.List[object]]::new()
$collect={
 param($name,$kind,[int]$address,[int]$length,$section,$placements)
 if($kind -ne 'Body'){return}
 $fixups=@(foreach($item in $section.Relocations){
   if($item.Offset -ge $length){continue}
   $dest=if($null -ne $item.LocalValue){$address+$item.LocalValue}else{$placements[$item.Symbol]}
   if($null -eq $dest){throw "Missing symbol $($item.Symbol)"}
   [pscustomobject]@{at=$item.Offset;kind=$item.Type;name=$item.Symbol;local=$item.LocalValue;dvd=$dest}
 })
 $bodies.Add([pscustomobject]@{va=$address;symbol=$name;body=[Convert]::ToBase64String($section.Bytes,0,$length);fixups=$fixups})
}.GetNewClosure()
$opts=@{Iso=$iso;Compiler="$Root/toolchains/vc42/CL.EXE";OnMatch=$collect}
& "$PSScriptRoot/../legacy/Compare-WindowGeometry.ps1" @opts -Linker "$Root/toolchains/vc42/LINK.EXE" | Out-Null
& "$PSScriptRoot/../legacy/Compare-WindowConstruction.ps1" @opts | Out-Null
& "$PSScriptRoot/../legacy/Compare-RetailMedia.ps1" @opts -IncludeCandidates -AllowCandidateDifferences | Out-Null
$bodies|ConvertTo-Json -Depth 5 -Compress|Set-Content (Join-Path $OutDir 'objects.json') -Encoding utf8NoBOM
Write-Output "$($bodies.Count) verified DVD objects"
