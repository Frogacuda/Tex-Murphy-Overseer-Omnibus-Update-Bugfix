param(
    [string]$Iso = (Join-Path $PSScriptRoot 'Tex Murphy - Overseer (USA).iso'),
    [string]$Compiler = (Join-Path $PSScriptRoot 'toolchains\vc42\CL.EXE'),
    [string]$Linker = (Join-Path $PSScriptRoot 'toolchains\vc42\LINK.EXE'),
    [scriptblock]$OnMatch
)

$ErrorActionPreference = 'Stop'
Import-Module (Join-Path $PSScriptRoot 'RetailOverseer.psm1')
Import-Module (Join-Path $PSScriptRoot 'RecoveryCoff.psm1')
$retailImage = Read-OverseerRetailImage $Iso
$scratch = New-Item -ItemType Directory -Path (Join-Path $env:TEMP ("overseer-" + [guid]::NewGuid()))

$addresses = [ordered]@{
    'Window::WindowRectSetter' = @(0x1000, 55)
    'Window::ParentSized' = @(0x1040, 24)
    'Window::WantFocus' = @(0x1060, 27)
    'Window::OnSysKeyUp' = @(0x1080, 24)
    'Window::OnKeyUp' = @(0x10A0, 24)
    'Window::OnHotKey' = @(0x10C0, 22)
    'Window::OnLBDown' = @(0x10E0, 24)
    'Window::OnLBUp' = @(0x1100, 24)
    'Window::OnLBDblClick' = @(0x1120, 24)
    'Window::OnRBDown' = @(0x1140, 24)
    'Window::OnRBUp' = @(0x1160, 24)
    'Window::OnRBDblClick' = @(0x1180, 24)
    'Window::OnMBDown' = @(0x11A0, 24)
    'Window::OnMBUp' = @(0x11C0, 24)
    'Window::OnMBDblClick' = @(0x11E0, 24)
    'Window::OnMouseMove' = @(0x1200, 24)
    'Window::OnSetFocus' = @(0x1220, 22)
    'Window::OnLooseFocus' = @(0x1240, 24)
    'Window::OnOwnerDraw' = @(0x1260, 24)
    'Window::OnTimer' = @(0x1280, 24)
    'Window::SetEnterKeyToDefault' = @(0x12A0, 22)
    'Window::ClearEnterKeyDefault' = @(0x12C0, 22)
    'Window::SetDefault' = @(0x12E0, 24)
    'Window::Type' = @(0x1300, 27)
    'Window::WindowRect' = @(0x15F0, 58)
    'Window::Right' = @(0x1630, 33)
    'Window::Left' = @(0x1660, 33)
    'Window::Top' = @(0x1690, 33)
    'Window::Bottom' = @(0x16C0, 33)
    'Window::Height' = @(0x16F0, 49)
    'Window::Width' = @(0x1760, 49)
    'Window::GetID' = @(0x17A0, 28)
    'Window::SetID' = @(0x17C0, 33)
    'Window::GetStyle' = @(0x17F0, 28)
    'Window::SetStyle' = @(0x1810, 33)
    'Window::Parent' = @(0x1840, 28)
    'Window::FirstChild' = @(0x1860, 28)
    'Window::LastChild' = @(0x1880, 28)
    'Window::NextSibling' = @(0x18A0, 28)
    'Window::PrevSibling' = @(0x18C0, 28)
    'Window::IsHidden' = @(0x18E0, 47)
    'Window::GetControlColors' = @(0x1910, 43)
    'Window::GetText' = @(0x1940, 28)
    'Window::GetRestore' = @(0x1960, 28)
    'Window::WantDblClick' = @(0x1980, 47)
    'Window::IsEnabled' = @(0x19B0, 47)
    'Window::IsOwnerDraw' = @(0x19E0, 47)
    'Window::WantEnterKey' = @(0x1A10, 47)
    'Window::Refresh' = @(0x1A40, 36)
}
$addresses += [ordered]@{
    'WinMan::SetCaptionFont' = @(0x1B40, 36)
    'WinMan::GetCaptionFont' = @(0x1B70, 31)
    'WinMan::DontQuit' = @(0x1B90, 31)
    'WinMan::InFocus' = @(0x1BB0, 28)
    'WinMan::FocusCapture' = @(0x1BD0, 28)
    'WinMan::SetFocus' = @(0x1BF0, 33)
    'WinMan::NetFocus' = @(0x1C20, 28)
    'WinMan::SetCaptureChildExclude' = @(0x1C40, 33)
    'WinMan::Root' = @(0x1CA0, 28)
    'WinMan::Screen' = @(0x1CC0, 28)
    'WinMan::UserExit' = @(0x1CE0, 44)
    'WinMan::CancelUserExit' = @(0x1D10, 44)
    'WinMan::UserExitKey' = @(0x1D40, 31)
    'WinMan::SetKeyboardFocus' = @(0x1D60, 33)
    'WinMan::KeyboardFocus' = @(0x1D90, 57)
    'WinMan::ClearKeyboardFocus' = @(0x1DD0, 37)
    'WinMan::MonkeySetter' = @(0x1E00, 36)
    'WinMan::Monkey' = @(0x1E30, 31)
    'WinMan::GetDDVideo' = @(0x1E50, 28)
    'WinMan::RegisterTaskSwitchFunc' = @(0x1E70, 36)
}
$addresses['_abs'] = @(0x1730, 34)

$exportNames = @{}
foreach ($entry in (Get-PeNamedExports $retailImage)) {
    $exportNames[[int]$entry.RVA] = $entry.Name
}

$object = Join-Path $scratch.FullName 'window-geometry.obj'
& $Compiler /nologo /c /Od /Ob1 /Gy /G5 /Zl "/Fo$object" (Join-Path $PSScriptRoot 'window-geometry.cpp') | Out-Host
if ($LASTEXITCODE) { throw 'Compilation failed.' }
$coff = Read-CoffObject $object

$symbols = @{}
$order = [Collections.Generic.List[string]]::new()
$linkOptions = [Collections.Generic.List[string]]::new()
foreach ($option in '/nologo', '/dll', '/noentry', '/nodefaultlib', '/incremental:no', '/opt:ref', '/base:0x400000') {
    $linkOptions.Add($option)
}
foreach ($name in ($addresses.Keys | Sort-Object { $addresses[$_][0] })) {
    $retailRva = $addresses[$name][0]
    if ($name -eq '_abs') {
        $symbols[$name] = '_abs'
        # LINK 4.20 adds the x86 leading underscore to C names in /ORDER files.
        $order.Add('abs')
    } else {
        $symbol = $exportNames[$retailRva]
        if (!$symbol) { throw "No retail export at the reference RVA for $name." }
        $symbols[$name] = $symbol
        $order.Add($symbol)
        $linkOptions.Add("/export:$symbol")
    }
}

$orderPath = Join-Path $scratch.FullName 'retail.order'
$mapPath = Join-Path $scratch.FullName 'comparison.map'
$linkedPath = Join-Path $scratch.FullName 'comparison.dll'
$arguments = Join-Path $scratch.FullName 'link.rsp'
$order | Set-Content -Encoding ascii -LiteralPath $orderPath
$linkOptions.Add('/order:@"' + $orderPath + '"')
$linkOptions.Add('/map:"' + $mapPath + '"')
$linkOptions.Add('/out:"' + $linkedPath + '"')
$linkOptions.Add('"' + $object + '"')
$linkOptions | Set-Content -Encoding ascii -LiteralPath $arguments
& $Linker "@$arguments" | Out-Host
if ($LASTEXITCODE) { throw 'Linking failed.' }

$linkedAddresses = @{}
foreach ($line in (Get-Content -LiteralPath $mapPath)) {
    if ($line -match '^\s+[0-9A-F]{4}:[0-9A-F]{8}\s+(\S+)\s+([0-9A-F]{8})\s+f\s') {
        $linkedAddresses[$Matches[1]] = [Convert]::ToInt32($Matches[2], 16) - 0x400000
    }
}

if ($OnMatch) {
    $placements = @{}
    foreach ($label in $addresses.Keys) {
        $placements[$symbols[$label]] = $retailImage.ImageBase + $addresses[$label][0]
    }
}
$linkedImage = Read-Pe32Image ([IO.File]::ReadAllBytes($linkedPath))
$mismatches = [Collections.Generic.List[string]]::new()
foreach ($name in ($addresses.Keys | Sort-Object { $addresses[$_][0] })) {
    $retailRva, $length = $addresses[$name]
    $linkedRva = $linkedAddresses[$symbols[$name]]
    if (!$linkedRva) { throw "No linked address for $name." }
    $original = [Convert]::ToHexString($retailImage.Bytes, (Get-PeFileOffset $retailImage $retailRva $length), $length)
    $rebuilt = [Convert]::ToHexString($linkedImage.Bytes, (Get-PeFileOffset $linkedImage $linkedRva $length), $length)
    $section = Get-CoffSection $symbols[$name] $coff
    $matchesRetail = $length -eq $section.Bytes.Length -and $original -ceq $rebuilt
    if (!$matchesRetail) { $mismatches.Add($name) }
    if ($OnMatch -and $matchesRetail) {
        & $OnMatch $name Body ($retailImage.ImageBase + $retailRva) $length $section $placements
    }
    [pscustomobject]@{
        Method = $name
        RetailRVA = '0x{0:X4}' -f $retailRva
        LinkedRVA = '0x{0:X4}' -f $linkedRva
        Bytes = $length
        Result = if ($matchesRetail) { 'Exact linked body match' } else { 'Mismatch' }
    }
}
if ($mismatches.Count) {
    throw "Retail function body comparisons failed for $($mismatches -join ', ')."
}
