param(
    [string]$Iso = (Join-Path $PSScriptRoot 'Tex Murphy - Overseer (USA).iso'),
    [string]$Compiler = (Join-Path $PSScriptRoot 'toolchains\vc42\CL.EXE'),
    [scriptblock]$OnMatch
)

$ErrorActionPreference = 'Stop'
Import-Module (Join-Path $PSScriptRoot 'RetailOverseer.psm1')
$retailImage = Read-OverseerRetailImage $Iso
$scratch = New-Item -ItemType Directory -Path (Join-Path $env:TEMP ("overseer-" + [guid]::NewGuid()))
$objectPath = Join-Path $scratch.FullName 'construction.obj'
& $Compiler /nologo /c /Od /Ob1 /Gy /G5 /DOVERSEER_COMPARE_CONSTRUCTORS "/Fo$objectPath" (Join-Path $PSScriptRoot 'window-geometry.cpp') | Out-Host
if ($LASTEXITCODE) { throw 'Compilation failed.' }
Import-Module (Join-Path $PSScriptRoot 'RecoveryCoff.psm1')
$coff = Read-CoffObject $objectPath

# Retail addresses are keyed by the compiler symbol rather than by instruction offset.
$addresses = @{}
foreach ($entry in (Get-PeNamedExports $retailImage)) {
    $addresses[$entry.Name] = $entry.VA
}

$retailRelocations = [Collections.Generic.HashSet[uint32]]::new()
foreach ($rva in (Get-PeRelocationRvas $retailImage)) {
    [void]$retailRelocations.Add($rva)
}
$addresses['??_7Window@@6B@'] = 0x51F000
$addresses['??3@YAXPAX@Z'] = 0x4242BB
$addresses['?windowManager@@3PAVWinMan@@A'] = 0x533214
$addresses['?defaultControlColors@@3UControlColor@@A'] = 0x588100
$addresses['??_GWindow@@UAEPAXI@Z'] = 0x401AA0
$addresses['??_EWindow@@UAEPAXI@Z'] = 0x401AA0

$lengths = [ordered]@{
    '??0Window@@QAE@PADHHHHPAV0@HK@Z' = 137
    '??0Window@@QAE@PADHHPAV0@HK@Z' = 133
    '??0Window@@QAE@HHHHPAV0@HK@Z' = 133
    '??0Window@@QAE@HHPAV0@HK@Z' = 129
    '??0Window@@QAE@PADPAV0@HK@Z' = 129
    '??0Window@@QAE@PAV0@HK@Z' = 278
    '??1Window@@UAE@XZ' = 89
    '??_GWindow@@UAEPAXI@Z' = 57
    '?OpenWindow@Window@@IAEXHHHHPAV1@HK@Z' = 425
    '?OpenWindow@Window@@IAEXPADHHHHPAV1@HK@Z' = 80
    '?SetParent@Window@@QAEXPAV1@@Z' = 67
    '?AppendChild@Window@@QAEXPAV1@@Z' = 173
    '?RemoveChild@Window@@QAEXPAV1@@Z' = 179
    '?CloseWindow@Window@@UAEXXZ' = 350
    '?IsDescendedFrom@Window@@QAEHPAV1@@Z' = 83
    '?AltIsDown@Window@@QAEHXZ' = 31
    '?OnSysKeyDown@Window@@UAEXH@Z' = 65
    '?OnKeyDown@Window@@UAEXH@Z' = 24
    '?OnCommand@Window@@UAEXPAV1@H@Z' = 131
    '?OnHelp@Window@@UAEXXZ' = 71
    '?OnCancel@Window@@UAEXXZ' = 22
    '?OnOK@Window@@UAEXXZ' = 22
    '?OnShiftChanged@Window@@UAEXH@Z' = 77
    '?Paint@Window@@UAEXXZ' = 22
    '?SetControlColors@Window@@QAEXUControlColor@@@Z' = 40
    '?OnHitTest@Window@@UAEHHH@Z' = 161
    '?SetRestore@Window@@QAEXXZ' = 48
    '?IsVisible@Window@@QAEHXZ' = 28
    '?OnEnable@Window@@UAEXXZ' = 52
    '?OnDisable@Window@@UAEXXZ' = 52
    '?SetOwnerDraw@Window@@QAEXXZ' = 32
    '?SetDblClick@Window@@QAEXXZ' = 32
    '?OnNetworkReceive@Window@@UAEXPAXK@Z' = 24
    '?CaptureFocus@Window@@QAEXH@Z' = 120
    '?ReleaseFocus@Window@@QAEXXZ' = 84
    '?CaptureNet@Window@@QAEXXZ' = 78
    '?ReleaseNet@Window@@QAEXXZ' = 72
    '?ShowHidden@Window@@UAEXXZ' = 125
    '?MakeHidden@Window@@UAEXXZ' = 111
    '?MakeUnhidden@Window@@UAEXXZ' = 97
    '?Enable@Window@@QAEXXZ' = 129
    '?Disable@Window@@QAEXXZ' = 129
    '?OnSetText@Window@@UAEXXZ' = 52
    '?SetFocusCapture@WinMan@@QAEPAVWindow@@PAV2@H@Z' = 54
    '?ReleaseFocusCapture@WinMan@@QAEXPAVWindow@@@Z' = 43
    '?SetNetFocus@WinMan@@QAEPAVWindow@@PAV2@@Z' = 45
    '?ReleaseNetFocus@WinMan@@QAEXPAVWindow@@0@Z' = 48
    '?SetFocus@Window@@UAEHXZ' = 199
    '?ResetFocus@Window@@UAEXXZ' = 96
    '?NextFocus@Window@@QAEXXZ' = 442
    '?PrevFocus@Window@@QAEXXZ' = 367
}
$failed = 0
foreach ($name in $lengths.Keys) {
    $address = $addresses[$name]
    $section = Get-CoffSection $name $coff
    $rebuilt = Resolve-CoffSection $section $address $addresses $retailImage $retailRelocations
    $length = $lengths[$name]
    $offset = Get-PeFileOffset $retailImage ($address - $retailImage.ImageBase) $length
    $original = [Convert]::ToHexString($retailImage.Bytes, $offset, $length)
    $match = $original -ceq [Convert]::ToHexString($rebuilt)
    if ($OnMatch -and $match) { & $OnMatch $name Body $address $length $section $addresses }
    $firstDifference = $null
    if (!$match) {
        $failed++
        $firstDifference = 0
        $comparedLength = [Math]::Min($length, $rebuilt.Length)
        while ($firstDifference -lt $comparedLength -and $retailImage.Bytes[$offset + $firstDifference] -eq $rebuilt[$firstDifference]) {
            $firstDifference++
        }
        $firstDifference = '0x{0:X}' -f $firstDifference
    }
    [pscustomobject]@{
        Symbol = $name
        RetailRVA = '0x{0:X}' -f ($address - $retailImage.ImageBase)
        RetailBytes = $length
        ObjectBytes = $rebuilt.Length
        Relocations = $section.Relocations.Count
        FirstDifference = $firstDifference
        Result = if ($match) { 'Exact body match at retail placement' } else { 'Mismatch' }
    }
}

$tableName = '??_7Window@@6B@'
$table = Get-CoffSection $tableName $coff
$resolvedTable = Resolve-CoffSection $table $addresses[$tableName] $addresses $retailImage $retailRelocations
$slots = 55
$tableSize = 4 * $slots
$tableOffset = Get-PeFileOffset $retailImage ($addresses[$tableName] - $retailImage.ImageBase) $tableSize
$originalTable = [Convert]::ToHexString($retailImage.Bytes, $tableOffset, $tableSize)
$match = $table.Relocations.Count -eq $slots -and $resolvedTable.Length -ge $tableSize -and
    $originalTable -ceq [Convert]::ToHexString($resolvedTable, 0, $tableSize)
if (!$match) { $failed++ }
if ($OnMatch -and $match) { & $OnMatch $tableName Vtable $addresses[$tableName] $tableSize $table $addresses }
[pscustomobject]@{
    Symbol = $tableName
    RetailRVA = '0x{0:X}' -f ($addresses[$tableName] - $retailImage.ImageBase)
    RetailBytes = $tableSize
    ObjectBytes = $resolvedTable.Length
    Relocations = $table.Relocations.Count
    Result = if ($match) { 'Exact vtable slot match at retail placement' } else { 'Mismatch' }
}

# An array construction causes MSVC to emit the default-argument constructor closure.
# Compile it separately because array allocation also changes which deleting destructor is emitted.
$closureSource = Join-Path $scratch.FullName 'closure-probe.cpp'
$closureObject = Join-Path $scratch.FullName 'closure-probe.obj'
@"
#include "window-geometry.cpp"
Window* ConstructArrayForComparison(int count) { return new Window[count]; }
"@ | Set-Content -Encoding ascii -LiteralPath $closureSource
& $Compiler /nologo /c /Od /Ob1 /Gy /G5 /DOVERSEER_COMPARE_CONSTRUCTORS "/I$PSScriptRoot" "/Fo$closureObject" $closureSource | Out-Host
if ($LASTEXITCODE) { throw 'Default constructor closure probe compilation failed.' }

$closureName = '??_FWindow@@QAEXXZ'
$closureAddress = $addresses[$closureName]
$closure = Get-CoffSection $closureName (Read-CoffObject $closureObject)
$closureBytes = Resolve-CoffSection $closure $closureAddress $addresses $retailImage $retailRelocations
$closureLength = 36
$closureOffset = Get-PeFileOffset $retailImage ($closureAddress - $retailImage.ImageBase) $closureLength
$originalClosure = [Convert]::ToHexString($retailImage.Bytes, $closureOffset, $closureLength)
$match = $originalClosure -ceq [Convert]::ToHexString($closureBytes)
if (!$match) { $failed++ }
if ($OnMatch -and $match) { & $OnMatch $closureName Body $closureAddress $closureLength $closure $addresses }
[pscustomobject]@{
    Symbol = $closureName
    RetailRVA = '0x{0:X}' -f ($closureAddress - $retailImage.ImageBase)
    RetailBytes = $closureLength
    ObjectBytes = $closureBytes.Length
    Relocations = $closure.Relocations.Count
    Result = if ($match) { 'Exact body match at retail placement' } else { 'Mismatch' }
}
if ($failed) { throw "$failed retail construction comparisons failed." }
