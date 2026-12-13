function Read-CoffObject([string]$path) {
    $object = [IO.File]::ReadAllBytes($path)
    if ([BitConverter]::ToUInt16($object, 0) -ne 0x14C) { throw 'Expected an x86 COFF object.' }
    $symbolOffset = [BitConverter]::ToInt32($object, 8)
    $symbolCount = [BitConverter]::ToInt32($object, 12)
    $stringsOffset = $symbolOffset + 18 * $symbolCount
    $sectionOffset = 20 + [BitConverter]::ToUInt16($object, 16)
    $symbols = @{}
    $recordsByIndex = @{}
    for ($index = 0; $index -lt $symbolCount;) {
        $record = $symbolOffset + 18 * $index
        if ([BitConverter]::ToUInt32($object, $record) -eq 0) {
            $start = $stringsOffset + [BitConverter]::ToInt32($object, $record + 4)
            $end = [Array]::IndexOf($object, [byte]0, $start)
            $name = [Text.Encoding]::ASCII.GetString($object, $start, $end - $start)
        } else {
            $name = [Text.Encoding]::ASCII.GetString($object, $record, 8).TrimEnd([char]0)
        }
        $symbol = @{
            Name = $name
            Section = [BitConverter]::ToInt16($object, $record + 12)
            Value = [BitConverter]::ToUInt32($object, $record + 8)
        }
        $recordsByIndex[$index] = $symbol
        if ($object[$record + 16] -eq 2) {
            $symbols[$name] = $symbol
        }
        $index += 1 + $object[$record + 17]
    }
    @{
        Bytes = $object
        SectionOffset = $sectionOffset
        Symbols = $symbols
        RecordsByIndex = $recordsByIndex
    }
}



function Get-CoffData([string]$symbolName, [hashtable]$object, [int]$length) {
    $symbol = $object.Symbols[$symbolName]
    if (!$symbol -or $symbol.Section -lt 1) { throw "Missing COFF data symbol $symbolName." }
    $section = $object.SectionOffset + 40 * ($symbol.Section - 1)
    $sectionLength = [BitConverter]::ToInt32($object.Bytes, $section + 16)
    $raw = [BitConverter]::ToInt32($object.Bytes, $section + 20)
    if ($raw -le 0 -or $length -lt 1 -or $symbol.Value + $length -gt $sectionLength) {
        throw "COFF data for $symbolName falls outside the section's initialized contents."
    }
    $start = $raw + $symbol.Value
    return ,([byte[]]$object.Bytes[$start..($start + $length - 1)])
}

function Get-CoffSection([string]$symbolName, [hashtable]$units) {
    Get-CoffSectionFromRecord $units.Symbols[$symbolName] $units
}

function Get-CoffSectionFromRecord([hashtable]$symbol, [hashtable]$units) {
    $object = $units.Bytes
    if (!$symbol -or $symbol.Section -lt 1 -or $symbol.Value -ne 0) {
        throw "Expected a COFF symbol at the start of its section."
    }
    $section = $units.SectionOffset + 40 * ($symbol.Section - 1)
    $length = [BitConverter]::ToInt32($object, $section + 16)
    $raw = [BitConverter]::ToInt32($object, $section + 20)
    $relocations = [BitConverter]::ToInt32($object, $section + 24)
    $count = [BitConverter]::ToUInt16($object, $section + 32)
    @{
        Bytes = [byte[]]$object[$raw..($raw + $length - 1)]
        Relocations = @(
            for ($i = 0; $i -lt $count; $i++) {
                $record = $relocations + 10 * $i
                $target = $units.RecordsByIndex[[BitConverter]::ToInt32($object, $record + 4)]
                [pscustomobject]@{
                    Offset = [BitConverter]::ToInt32($object, $record)
                    Symbol = $target.Name
                    Record = $target
                    LocalValue = if ($target.Section -eq $symbol.Section) { $target.Value } else { $null }
                    Type = [BitConverter]::ToUInt16($object, $record + 8)
                }
            }
        )
    }
}

function Resolve-CoffSection([hashtable]$section, [int]$address, [hashtable]$addresses, $retailImage, $retailRelocations) {
    $bytes = [byte[]]$section.Bytes.Clone()
    $absoluteOffsets = [Collections.Generic.HashSet[int]]::new()
    foreach ($fixup in $section.Relocations) {
        if ($null -ne $fixup.LocalValue) {
            $target = $address + $fixup.LocalValue
        } elseif ($addresses.ContainsKey($fixup.Symbol)) {
            $target = $addresses[$fixup.Symbol]
        } else {
            throw "Unmapped COFF relocation for $($fixup.Symbol)."
        }
        $addend = [BitConverter]::ToInt32($bytes, $fixup.Offset)
        $value = switch ($fixup.Type) {
            6 {
                $rva = $address + $fixup.Offset - $retailImage.ImageBase
                if ($fixup.Symbol -eq '__except_list' -and $target -eq 0 -and $addend -eq 0) {
                    if ($retailRelocations.Contains($rva)) {
                        throw "Unexpected retail base relocation for the absolute SEH chain at RVA $('0x{0:X}' -f $rva)."
                    }
                } elseif (!$retailRelocations.Contains($rva)) {
                    throw "Expected a retail base relocation at RVA $('0x{0:X}' -f $rva)."
                } else {
                    [void]$absoluteOffsets.Add($fixup.Offset)
                }
                $target + $addend
            }
            20 { $target + $addend - ($address + $fixup.Offset + 4) } # IMAGE_REL_I386_REL32
            default { throw "Unexpected COFF relocation type $($fixup.Type)." }
        }
        [BitConverter]::GetBytes([int]$value).CopyTo($bytes, $fixup.Offset)
    }
    # A literal preferred-base address can match all four bytes while omitting
    # the loader relocation needed when Windows places the image elsewhere.
    $startRva = $address - $retailImage.ImageBase
    for ($i = 0; $i -lt $bytes.Length; $i++) {
        if ($retailRelocations.Contains([uint32]($startRva + $i)) -and !$absoluteOffsets.Contains($i)) {
            throw ('Missing COFF base relocation for retail RVA 0x{0:X}.' -f ($startRva + $i))
        }
    }
    return ,$bytes
}

Export-ModuleMember -Function Read-CoffObject,Get-CoffData,Get-CoffSection,Get-CoffSectionFromRecord,Resolve-CoffSection
