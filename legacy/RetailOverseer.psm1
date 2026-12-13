Set-StrictMode -Version Latest

function Read-Pe32Image {
    param([Parameter(Mandatory)][byte[]]$Bytes)

    $peOffset = [BitConverter]::ToInt32($Bytes, 0x3C)
    if ([BitConverter]::ToUInt16($Bytes, 0) -ne 0x5A4D -or
        [BitConverter]::ToUInt32($Bytes, $peOffset) -ne 0x4550 -or
        [BitConverter]::ToUInt16($Bytes, $peOffset + 4) -ne 0x14C) {
        throw 'Expected an x86 Portable Executable.'
    }
    $sectionCount = [BitConverter]::ToUInt16($Bytes, $peOffset + 6)
    $optionalSize = [BitConverter]::ToUInt16($Bytes, $peOffset + 20)
    $optional = $peOffset + 24
    if ($optionalSize -lt 96 -or [BitConverter]::ToUInt16($Bytes, $optional) -ne 0x10B) {
        throw 'Expected a PE32 optional header.'
    }

    $directoryCount = [BitConverter]::ToUInt32($Bytes, $optional + 92)
    if ($directoryCount -gt [Math]::Floor(($optionalSize - 96) / 8)) {
        throw 'PE directory table is outside the optional header.'
    }
    $directories = @(
        for ($i = 0; $i -lt $directoryCount; $i++) {
            $record = $optional + 96 + 8 * $i
            [pscustomobject]@{
                RVA = [BitConverter]::ToUInt32($Bytes, $record)
                Size = [BitConverter]::ToUInt32($Bytes, $record + 4)
            }
        }
    )

    $sections = @(
        for ($i = 0; $i -lt $sectionCount; $i++) {
            $record = $optional + $optionalSize + 40 * $i
            [pscustomobject]@{
                Name = [Text.Encoding]::ASCII.GetString($Bytes, $record, 8).TrimEnd([char]0)
                VirtualSize = [BitConverter]::ToUInt32($Bytes, $record + 8)
                RVA = [BitConverter]::ToUInt32($Bytes, $record + 12)
                FileSize = [BitConverter]::ToUInt32($Bytes, $record + 16)
                FileOffset = [BitConverter]::ToUInt32($Bytes, $record + 20)
                Flags = [BitConverter]::ToUInt32($Bytes, $record + 36)
            }
        }
    )
    [pscustomobject]@{
        Bytes = $Bytes
        ImageBase = [BitConverter]::ToUInt32($Bytes, $optional + 28)
        EntryRVA = [BitConverter]::ToUInt32($Bytes, $optional + 16)
        LinkerVersion = '{0}.{1:D2}' -f $Bytes[$optional + 2], $Bytes[$optional + 3]
        Timestamp = [DateTimeOffset]::FromUnixTimeSeconds([BitConverter]::ToUInt32($Bytes, $peOffset + 8))
        HeaderSize = [BitConverter]::ToUInt32($Bytes, $optional + 60)
        Sections = $sections
        Directories = $directories
    }
}

function Read-OverseerRetailImage {
    param([Parameter(Mandatory)][string]$Iso)

    $path = (Resolve-Path -LiteralPath $Iso).ProviderPath
    $tar = (Get-Command tar.exe -CommandType Application -ErrorAction Stop).Source
    $start = [Diagnostics.ProcessStartInfo]::new($tar)
    foreach ($argument in '-xOf', $path, 'OVERSEER/OVERSEER.EXE') {
        $start.ArgumentList.Add($argument)
    }
    $start.RedirectStandardOutput = $true
    $process = [Diagnostics.Process]::Start($start)
    $stream = [IO.MemoryStream]::new()
    try {
        $process.StandardOutput.BaseStream.CopyTo($stream)
        $process.WaitForExit()
        if ($process.ExitCode) { throw 'Could not extract the retail executable.' }
        $bytes = $stream.ToArray()
    } finally {
        $stream.Dispose()
        $process.Dispose()
    }

    $hash = [Convert]::ToHexString([Security.Cryptography.SHA256]::HashData($bytes))
    if ($hash -ne 'DDCD4A2E907B976A14232F9DD9B63B8EBF5D6A836C8C58DD2D0DFD6C2C2F5D71') {
        throw 'The executable does not match the reference retail DVD revision.'
    }
    Read-Pe32Image $bytes
}

function Get-PeFileOffset {
    param([Parameter(Mandatory)]$Image, [uint32]$RVA, [ValidateRange(1, 2147483647)][int]$Length = 1)

    if ([long]$RVA + $Length -le $Image.HeaderSize) {
        return [int]$RVA
    }
    foreach ($section in $Image.Sections) {
        $relative = [long]$RVA - $section.RVA
        if ($relative -ge 0 -and $relative + $Length -le $section.FileSize) {
            $offset = $section.FileOffset + $relative
            if ($offset + $Length -gt $Image.Bytes.Length) { throw 'PE section extends beyond the image.' }
            return [int]$offset
        }
    }
    throw "PE range at RVA $('0x{0:X}' -f $RVA) does not have $Length file-backed bytes."
}

function Read-PeAscii {
    param($Image, [uint32]$RVA)
    $offset = Get-PeFileOffset $Image $RVA
    $end = [Array]::IndexOf($Image.Bytes, [byte]0, $offset)
    if ($end -lt 0) { throw 'Unterminated PE string.' }
    [Text.Encoding]::ASCII.GetString($Image.Bytes, $offset, $end - $offset)
}

function Get-PeNamedExports {
    param([Parameter(Mandatory)]$Image)

    if (!$Image.Directories.Count -or !$Image.Directories[0].RVA) { return }
    $directory = $Image.Directories[0]
    $table = Get-PeFileOffset $Image $directory.RVA 40
    $bytes = $Image.Bytes
    $ordinalBase = [BitConverter]::ToUInt32($bytes, $table + 16)
    $functionCount = [BitConverter]::ToUInt32($bytes, $table + 20)
    $nameCount = [BitConverter]::ToUInt32($bytes, $table + 24)
    if (!$nameCount) { return }
    $functions = Get-PeFileOffset $Image ([BitConverter]::ToUInt32($bytes, $table + 28)) (4 * $functionCount)
    $names = Get-PeFileOffset $Image ([BitConverter]::ToUInt32($bytes, $table + 32)) (4 * $nameCount)
    $ordinals = Get-PeFileOffset $Image ([BitConverter]::ToUInt32($bytes, $table + 36)) (2 * $nameCount)
    for ($i = 0; $i -lt $nameCount; $i++) {
        $index = [BitConverter]::ToUInt16($bytes, $ordinals + 2 * $i)
        if ($index -ge $functionCount) { throw 'PE export ordinal exceeds the address table.' }
        $rva = [BitConverter]::ToUInt32($bytes, $functions + 4 * $index)
        $forwarded = $rva -ge $directory.RVA -and $rva -lt ([long]$directory.RVA + $directory.Size)
        [pscustomobject]@{
            Name = Read-PeAscii $Image ([BitConverter]::ToUInt32($bytes, $names + 4 * $i))
            Ordinal = $ordinalBase + $index
            RVA = $rva
            VA = $Image.ImageBase + $rva
            Forwarder = if ($forwarded) { Read-PeAscii $Image $rva } else { $null }
        }
    }
}

function Get-PeRelocationRvas {
    param([Parameter(Mandatory)]$Image)

    if ($Image.Directories.Count -le 5 -or !$Image.Directories[5].RVA) { return }
    $directory = $Image.Directories[5]
    $start = Get-PeFileOffset $Image $directory.RVA $directory.Size
    $end = $start + $directory.Size
    for ($block = $start; $block -lt $end;) {
        if ($end - $block -lt 8) { throw 'Truncated PE relocation block.' }
        $page = [BitConverter]::ToUInt32($Image.Bytes, $block)
        $size = [BitConverter]::ToUInt32($Image.Bytes, $block + 4)
        if ($size -lt 8 -or ($size % 2) -or $block + $size -gt $end) {
            throw 'Invalid PE relocation block size.'
        }
        for ($item = $block + 8; $item -lt $block + $size; $item += 2) {
            $entry = [BitConverter]::ToUInt16($Image.Bytes, $item)
            $type = $entry -shr 12
            if ($type -eq 3) {
                $page + ($entry -band 0xFFF)
            } elseif ($type -ne 0) {
                throw "Unexpected x86 PE relocation type $type."
            }
        }
        $block += $size
    }
}

function Get-PeImports {
    param([Parameter(Mandatory)]$Image)

    if ($Image.Directories.Count -le 1 -or !$Image.Directories[1].RVA) { return }
    $directory = $Image.Directories[1]
    $descriptors = Get-PeFileOffset $Image $directory.RVA $directory.Size
    $bytes = $Image.Bytes
    $ordinalFlag = [uint32]2147483648
    for ($i = 0; $i + 20 -le $directory.Size; $i += 20) {
        $descriptor = $descriptors + $i
        $lookup = [BitConverter]::ToUInt32($bytes, $descriptor)
        $nameRva = [BitConverter]::ToUInt32($bytes, $descriptor + 12)
        $iat = [BitConverter]::ToUInt32($bytes, $descriptor + 16)
        if (!$nameRva -and !$lookup -and !$iat) { return }
        if (!$lookup) { $lookup = $iat }
        $dll = Read-PeAscii $Image $nameRva
        for ($slot = 0; ; $slot += 4) {
            $lookupOffset = Get-PeFileOffset $Image ($lookup + $slot) 4
            $value = [BitConverter]::ToUInt32($bytes, $lookupOffset)
            if (!$value) { break }
            $byOrdinal = ($value -band $ordinalFlag) -ne 0
            [pscustomobject]@{
                Module = $dll
                Name = if (!$byOrdinal) { Read-PeAscii $Image ($value + 2) } else { $null }
                Ordinal = if ($byOrdinal) { $value -band 0xFFFF } else { $null }
                IatRVA = $iat + $slot
                IatVA = $Image.ImageBase + $iat + $slot
            }
        }
    }
    throw 'PE import descriptor table has no terminator.'
}

Export-ModuleMember -Function Read-Pe32Image,Read-OverseerRetailImage,Get-PeFileOffset,Get-PeNamedExports,Get-PeRelocationRvas,Get-PeImports
