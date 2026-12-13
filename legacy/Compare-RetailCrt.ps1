param($Compiler, $SourceKit, $Scratch, $Retail, $Relocations, [scriptblock]$OnMatch)
$ErrorActionPreference = 'Stop'
$manifest = Get-Content (Join-Path $PSScriptRoot 'retail-crt-functions.json') -Raw | ConvertFrom-Json -AsHashtable
$objects = New-Item -ItemType Directory -Path (Join-Path $Scratch 'crt')
foreach ($group in ($manifest | Group-Object { if ($_.mode -eq "RecoveredMASM") { $_.symbol } else { $_.file + "|" + $_.mode } })) {
    $file = $group.Group[0].file
    $mode = $group.Group[0].mode
    $source = Join-Path $SourceKit "CRT/SRC/$file"
    $objectPath = Join-Path $objects.FullName ([IO.Path]::GetFileName($file) + $mode + '.obj')
    $asmOptions = @()
    if ($mode -eq "RecoveredMASM") {
        $source = Join-Path $PSScriptRoot $file
        $entry = $group.Group[0].symbol
        $objectPath = Join-Path $objects.FullName ($entry + ".obj")
        $asmOptions = @("/DBUILD_$entry")
    }
    if ($source.EndsWith('.ASM')) {
        if (!$assembler) {
            $assembler = (Get-Command ml.exe -ErrorAction SilentlyContinue | Select-Object -First 1).Source
            if (!$assembler) {
                $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
                $assembler = & $vswhere -latest -products '*' -find 'VC\Tools\MSVC\*\bin\Hostx64\x86\ml.exe' | Select-Object -First 1
            }
            if (!$assembler) { throw 'The VC4.2 assembly sources require the x86 Microsoft Macro Assembler (ml.exe).' }
        }
        & $assembler @asmOptions /c /nologo /coff /Cx /Zm /DQUIET '/D?QUIET' /Di386 /D_WIN32 /DWIN32 "/I$SourceKit/CRT/SRC" "/Fo$objectPath" $source | Out-Host
    } else {
        $options = @('/O2')
        if ($mode -eq 'NoIntrinsic') { $options += '/Oi-' }
        if ($mode -ne 'NoMBCS') { $options += '/D_MBCS','/D_MB_MAP_DIRECT' }
        & $Compiler /nologo /c @options /GB /Gy /GF /DWIN32 /DWINHEAP /D_CRTBLD "/I$SourceKit/CRT/SRC" "/I$SourceKit/INCLUDE" "/Fo$objectPath" $source | Out-Host
    }
    if ($LASTEXITCODE) { throw "CRT compilation failed for $source" }
    $object = Read-CoffObject $objectPath
    foreach ($item in $group.Group) {
        if ($item.storage -eq 3) {
            $symbols = @($object.RecordsByIndex.Values | Where-Object { $_.Name -ceq $item.symbol -and $_.Section -gt 0 -and $_.Value -eq 0 })
            if ($symbols.Count -ne 1) { throw "Ambiguous static CRT symbol $($item.symbol)" }
            $section = Get-CoffSectionFromRecord $symbols[0] $object
        } else { $section = Get-CoffSection $item.symbol $object }
        $body = Resolve-CoffSection $section $item.va $item.targets $Retail $Relocations
        $rva = $item.va - $Retail.ImageBase
        $offset = Get-PeFileOffset $Retail $rva $item.size
        if ($body.Length -ne $item.size -or [Convert]::ToHexString($body) -cne [Convert]::ToHexString($Retail.Bytes,$offset,$item.size)) {
            throw "CRT body mismatch for $($item.symbol) at RVA $rva"
        }
        if ($OnMatch) { & $OnMatch $item.symbol Body $item.va $item.size $section $item.targets }
        [pscustomobject]@{
            Symbol=$item.symbol; RetailRVA=('0x{0:X}' -f $rva); RetailBytes=$item.size
            ObjectBytes=$body.Length; Relocations=$section.Relocations.Count; DifferentBytes=0
            Result='Exact body match at retail placement'
        }
    }
}

