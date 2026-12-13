param($Compiler, $Scratch, $Retail, $Relocations, [scriptblock]$OnMatch)
$ErrorActionPreference = 'Stop'
$librarian = Join-Path (Split-Path $Compiler) 'LIB.EXE'
$imports = @(Get-PeImports $Retail)
$entries = Get-Content "$PSScriptRoot/retail-import-thunks.json" -Raw | ConvertFrom-Json
foreach ($group in ($entries | Group-Object module)) {
    $name = $group.Name
    $definition = Join-Path $Scratch "$name.def"
    $library = Join-Path $Scratch "$name.lib"
    @("LIBRARY $name", 'EXPORTS') + @($group.Group.name) | Set-Content $definition -Encoding ascii
    & $librarian /nologo /machine:i386 "/def:$definition" "/out:$library" | Out-Host
    if ($LASTEXITCODE) { throw "Import library generation failed for $name" }
    $archive = [IO.File]::ReadAllBytes($library)
    if ([Text.Encoding]::ASCII.GetString($archive,0,8) -ne "!<arch>`n") { throw "Invalid COFF archive for $name" }
    $seen = @{}
    for ($pos = 8; $pos + 60 -le $archive.Length;) {
        $length = [int][Text.Encoding]::ASCII.GetString($archive,$pos+48,10).Trim()
        $start = $pos+60
        $pos = $start+$length+($length % 2)
        if ($start+$length -gt $archive.Length) { throw "Invalid archive member for $name" }
        if ($length -lt 20 -or [BitConverter]::ToUInt16($archive,$start) -ne 0x14c) { continue }
        $member = Join-Path $Scratch "$name-$start.obj"
        [IO.File]::WriteAllBytes($member,[byte[]]$archive[$start..($start+$length-1)])
        $object = Read-CoffObject $member
        foreach ($entry in $group.Group) {
            $api = $entry.name
            if (!$object.Symbols.ContainsKey("_$api")) { continue }
            $import = @($imports | Where-Object { $_.Name -ceq $api -and $_.Module -ieq $name })
            if ($import.Count -ne 1 -or $seen.ContainsKey($api)) { throw "Ambiguous import $name $api" }
            $section = Get-CoffSection "_$api" $object
            $address = [int]$entry.address
            $targets = @{ "__imp__$api" = $import[0].IatVA }
            $body = Resolve-CoffSection $section $address $targets $Retail $Relocations
            $rva = $address - $Retail.ImageBase
            $offset = Get-PeFileOffset $Retail $rva 6
            if ($body.Length -ne 6 -or $section.Relocations.Count -ne 1 -or [Convert]::ToHexString($body) -cne [Convert]::ToHexString($Retail.Bytes,$offset,6)) { throw "Import thunk mismatch for $name $api" }
            $seen[$api] = $true
            $symbol = "$name!$api"
            if ($OnMatch) { & $OnMatch $symbol Body $address 6 $section $targets }
            [pscustomobject]@{ Symbol=$symbol; RetailRVA=('0x{0:X}' -f $rva); RetailBytes=6; ObjectBytes=6; Relocations=1; DifferentBytes=0; FirstDifference=$null; Result='Exact body match at retail placement' }
        }
    }
    if ($seen.Count -ne $group.Count) { throw "Incomplete import library for $name" }
}
