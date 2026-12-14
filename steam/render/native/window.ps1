if(!(Test-Path audio-v2)){Copy-Item ac3/src audio-v2 -Recurse}
$s=Get-Content ac3/src/decoder/AC3Imdct.h -Raw
$s.Replace('float x = i * (256 - i)',"// Study adaptation: the Bessel helper expects the square of the full argument.`n    float x = 4.0f * i * (256 - i)")|Set-Content audio-v2/decoder/AC3Imdct.h
